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
	
	RootComponent = Mesh;

	// bind events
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
}

void APushable::SendIt(AActor* Sender, const float SendForce, UImpactData* HitImpactData)
{
	HitImpactParams = HitImpactData;
	Swoosh->Play();

	TArray<UNiagaraComponent*> TravelTrailComponents = {};
	GetComponents<UNiagaraComponent>(TravelTrailComponents);
	
	for (UNiagaraComponent* TravelTrailComponent : TravelTrailComponents)
	{
		TravelTrailComponent->Activate();
	}

	if (!Sender) return;
	
	FVector SenderToPushable = GetActorLocation() - Sender->GetActorLocation();

	FVector ForceVector;
	if (abs(SenderToPushable.X) >= abs(SenderToPushable.Y))
	{
		ForceVector = FVector(FMath::Sign(SenderToPushable.X) * (SendForce), 0.0f, 0.0f);
	}
	else
	{
		ForceVector = FVector(0.0f, FMath::Sign(SenderToPushable.Y) * (SendForce), 0.0f);
	}
	
	Mesh->AddImpulse(ForceVector, NAME_None, true);
}

void APushable::OnHit(AActor* HitActor,
	AActor* OtherActor,
	FVector NormalImpulse,
	const FHitResult& Hit)
{
	if (GetVelocity().Length() > 1.0f)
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
				PushableHealth--;
				if (PushableHealth <= 0)
				{
					Explode();
				}
				ActorsToAvoid.AddUnique(HitActor);
			}
		}
	}
}

void APushable::Explode()
{
	Swoosh->Stop();
	const TObjectPtr<ABaseChaosImpact> Impact = Cast<ABaseChaosImpact>(
		GetWorld()->SpawnActor(ABaseChaosImpact::StaticClass()));
	UFMODBlueprintStatics::PlayEventAtLocation(GetWorld(), HitSound, GetTransform(), true);
	Impact->Initialize(HitImpactParams, FVector(1.0f, 1.0f, 1.0f));
	Impact->SetActorLocation(GetActorLocation());
	Impact->DoAllActions();
	Destroy();
}

void APushable::OnMouseEnter_Implementation()
{
	IInteractable::OnMouseEnter_Implementation();
}

void APushable::OnMouseExit_Implementation()
{
	IInteractable::OnMouseExit_Implementation();
}

void APushable::Interact_Implementation()
{
	return;
}

// Called every frame
void APushable::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

