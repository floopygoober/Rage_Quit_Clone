// Fill out your copyright notice in the Description page of Project Settings.


#include "Environment/Pushable.h"

#include "FMODBlueprintStatics.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
APushable::APushable()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// create components
	if (Mesh = Cast<UStaticMeshComponent>(GetComponentByClass(UStaticMeshComponent::StaticClass())); !Mesh)
	{
		Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	}
	if (Swoosh = Cast<UFMODAudioComponent>(GetComponentByClass(UFMODAudioComponent::StaticClass())); !Swoosh)
	{
		Swoosh = CreateDefaultSubobject<UFMODAudioComponent>("Swoosh");
	}
	if (TravelTrail = Cast<UNiagaraComponent>( GetComponentByClass(UNiagaraComponent::StaticClass())); !TravelTrail)
	{
		TravelTrail = CreateDefaultSubobject<UNiagaraComponent>("TravelTrail");
	}
	if (TravelTimeline = Cast<UTimelineComponent>( GetComponentByClass(UTimelineComponent::StaticClass())); !TravelTimeline)
	{
		TravelTimeline = CreateDefaultSubobject<UTimelineComponent>("TravelTimeline");
	}
	
	RootComponent = Mesh;

	OnActorHit.AddDynamic(this, &APushable::OnHit);
	
	RootComponent = Mesh;
	TravelTrail->SetupAttachment(RootComponent);
	Swoosh->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void APushable::BeginPlay()
{
	Super::BeginPlay();
	Mesh->SetSimulatePhysics(true);

	// Mesh->GetBodyInstance()->bLockXRotation
	// Mesh->BodyInstance.bLockRotation = true;
	Mesh->BodyInstance.bLockRotation = true;
	Mesh->BodyInstance.bLockXRotation = true;
	Mesh->BodyInstance.bLockYRotation = true;
	Mesh->BodyInstance.bLockZRotation = true;
	Mesh->RecreatePhysicsState();

	// timeline setup
	FOnTimelineFloat OnTimelineCallback;
	OnTimelineCallback.BindUFunction(this, FName("OnTimelineFloat"));
	FOnTimelineEventStatic OnTimelineFinishedCallback;
	OnTimelineFinishedCallback.BindUFunction(this, FName("OnTimelineFinished"));
	// create curve object in memory
	RuntimeCurve = NewObject<UCurveFloat>(this, FName("RuntimeCurve"));
	TravelTimeline->AddInterpFloat(RuntimeCurve, OnTimelineCallback);
	TravelTimeline->SetTimelineFinishedFunc(OnTimelineFinishedCallback);
}

void APushable::SendIt(AActor* Sender,
                       const float Distance,
                       const float Duration,
                       UImpactData* HitImpactData,
                       const bool RageSend = false)
{
	if (!Sender) return;
	
	bIsSent = true;
	HitImpactParams = HitImpactData;
	bIsRageSend = RageSend;
	StartPos = GetActorLocation();
	Swoosh->Play();

	// activate the travel trail particle effects
	TArray<UNiagaraComponent*> TravelTrailComponents = {};
	GetComponents<UNiagaraComponent>(TravelTrailComponents);
	
	for (UNiagaraComponent* TravelTrailComponent : TravelTrailComponents)
	{
		TravelTrailComponent->Activate();
	}

	// calculate the cardinal direction of the launch from the owners position
	FVector SenderToPushable = GetActorLocation() - Sender->GetActorLocation();
	if (abs(SenderToPushable.X) >= abs(SenderToPushable.Y))
	{
		MovementVector = FVector(FMath::Sign(SenderToPushable.X), 0.0f, 0.0f);
	}
	else
	{
		MovementVector = FVector(0.0f, FMath::Sign(SenderToPushable.Y), 0.0f);
	}

	// generate constant curve
	// i know this is a nasty way to LITERALLY get a const 1...
	// but it is a neat trick to create a timer that calls a function each tick, without
	// having to track a start time...
	// or having to create a timer to call a function on time end
	RuntimeCurve->FloatCurve.Reset();
	RuntimeCurve->FloatCurve.UpdateOrAddKey(0.0f, 1.0f);
	RuntimeCurve->FloatCurve.UpdateOrAddKey(Duration, 1.0f);
	TravelTimeline->SetTimelineLength(Duration);
	VelocityAtLaunch = MovementVector * 2 * Distance / Duration;
	Deceleration = -VelocityAtLaunch / Duration;
	TravelTimeline->PlayFromStart();
}

void APushable::OnTimelineFloat(const float CurveValue)
{
	// reposition by standard kinematic displacement
	float Time = TravelTimeline->GetPlaybackPosition();
	FVector DisplacementFromStartPos = VelocityAtLaunch * Time + 0.5f * Time * Time * Deceleration;
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::White, FString::SanitizeFloat(Time * Time));
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString::SanitizeFloat(Time));
	SetActorLocation(StartPos + DisplacementFromStartPos);
}

void APushable::OnTimelineFinished()
{
	bIsSent = false;
	// DEactivate the travel trail particle effects
	TArray<UNiagaraComponent*> TravelTrailComponents = {};
	GetComponents<UNiagaraComponent>(TravelTrailComponents);
	
	for (UNiagaraComponent* TravelTrailComponent : TravelTrailComponents)
	{
		TravelTrailComponent->Deactivate();
	}
}

void APushable::OnHit(AActor* HitActor,
                      AActor* OtherActor,
                      FVector NormalImpulse,
                      const FHitResult& Hit)
{
	if (bIsSent)
	{
		// if angle between down vector and collision is greater than MinDownAngle,
		// prevents exploding on contact with floor
		if (UKismetMathLibrary::DegAcos(UE::Geometry::Dot(Hit.Normal, GetActorUpVector())) >= MinDownAngleToHit)
		{
			ActorsToAvoid.Add(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
			if (ActorsToAvoid.Contains(OtherActor) == false)
			{
				// protection for the case when printer A hit printer B, printer A destroys itself,
				// pushesh printer B, which instantly collides with a currently null printer A
				// also generally good to have eh.
				if (!OtherActor) return;
				Explode();
				ActorsToAvoid.AddUnique(HitActor);

				// if rage send and object is WorldStatic channel, destroy printer
				if (!bIsRageSend)
				{
					Destroy();
					return;
				}
				
				if (bIsRageSend && Hit.Component->GetCollisionObjectType() == ECollisionChannel::ECC_WorldStatic) Destroy();
			}
		}
	}
}

void APushable::Explode()
{
	const TObjectPtr<ABaseChaosImpact> Impact = Cast<ABaseChaosImpact>(
		GetWorld()->SpawnActor(ABaseChaosImpact::StaticClass()));
	Impact->SetActorLocation(GetActorLocation());
	UFMODBlueprintStatics::PlayEventAtLocation(GetWorld(), HitSound, GetTransform(), true);
	Impact->Initialize(HitImpactParams, FVector(1.0f, 1.0f, 1.0f));
	Impact->DoAllActions();
}

// Called every frame
void APushable::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

