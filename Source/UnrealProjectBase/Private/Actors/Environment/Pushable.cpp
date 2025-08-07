// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/Environment/Pushable.h"

#include "FMODBlueprintStatics.h"
#include "Components/MultiNiagaraComponent.h"
#include "Controllers/CustomPlayerController.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
APushable::APushable()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// create components
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	Swoosh = CreateDefaultSubobject<UFMODAudioComponent>("Swoosh");
	TravelTrail = CreateDefaultSubobject<UMultiNiagaraComponent>("Travel Trail");
	TravelTrail->SetAutoActivate(false);
	TravelTimeline = CreateDefaultSubobject<UTimelineComponent>("Travel Timeline");
	ExplosionSpawnPoint = CreateDefaultSubobject<USceneComponent>("Explosion Spawn Point");
	
	RootComponent = Mesh;

	OnActorHit.AddDynamic(this, &APushable::OnHit);
	
	RootComponent = Mesh;
	TravelTrail->SetupAttachment(RootComponent);
	Swoosh->SetupAttachment(RootComponent);
	ExplosionSpawnPoint->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void APushable::BeginPlay()
{
	Super::BeginPlay();
	Mesh->SetSimulatePhysics(true);
	
	// lock rotation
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
	if (!Sender | bIsSent) return;
	
	bIsSent = true;
	HitImpactParams = HitImpactData;
	bIsRageSend = RageSend;
	StartPos = GetActorLocation();
	Swoosh->Play();

	// activate the travel trail particle effects
	TArray<UMultiNiagaraComponent*> TravelTrailComponents = {};
	GetComponents<UMultiNiagaraComponent>(TravelTrailComponents);
	
	for (UMultiNiagaraComponent* TravelTrailComponent : TravelTrailComponents)
	{
		TravelTrailComponent->ActivateWithSystem(bIsRageSend);
	}

	// calculate the cardinal direction of the launch from the owners ~~position~~ look direction
	FVector SenderToPushable = Sender->GetActorRotation().Vector();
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
	TravelTimeline->Stop();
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
	SetActorLocation(StartPos + DisplacementFromStartPos);
}

void APushable::OnTimelineFinished()
{
	bIsSent = false;
	// DEactivate the travel trail particle effects
	TArray<UMultiNiagaraComponent*> TravelTrailComponents = {};
	GetComponents<UMultiNiagaraComponent>(TravelTrailComponents);
	
	for (UMultiNiagaraComponent* TravelTrailComponent : TravelTrailComponents)
	{
		TravelTrailComponent->Deactivate();
	}
	
	Swoosh->Stop();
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
				// pushes printer B, which instantly collides with a currently null printer A
				// also generally good to have eh.
				if (!OtherActor) return;
				
				Explode();
			}
		}
	}
}

void APushable::Explode()
{
	// spawn impact object
	// set impact object location
	// play sound
	const TObjectPtr<ABaseChaosImpact> Impact = GetWorld()->SpawnActor<ABaseChaosImpact>(
		ExplosionSpawnPoint->GetComponentLocation(),
		FRotator::ZeroRotator);

	if (APawn* CPC = UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
	{
		Impact->SetInstigator(CPC);
		SetInstigator(CPC);
	}
	else
	{
		return;
	}
	
	// spawn the gc!
	GetWorld()->SpawnActor<AActor>(
		PrinterGC_BP,
		GetActorLocation(),
		GetActorRotation());

	// spawn the explosion!
	Impact->Initialize(HitImpactParams, {});
	Impact->DoAllActions();
	
	// basically disable printer as much as possible
	Mesh->SetVisibility(false);
	Mesh->SetSimulatePhysics(false);
	Mesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Swoosh->Stop();

	// wait a bit to actually destroy it
	FTimerHandle DestroyPrinterTimer;
	TWeakObjectPtr WeakThis = this;
	GetWorldTimerManager().SetTimer(
		DestroyPrinterTimer,
		FTimerDelegate::CreateLambda([WeakThis]()
		{
			if (WeakThis.IsValid())
			{
				WeakThis->DestroyEvent.Broadcast();
				WeakThis->Destroy();
			}
		}),
		5.0f,
		false
	);
	
	ExplodeEvent.Broadcast();
}

// Called every frame
void APushable::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

