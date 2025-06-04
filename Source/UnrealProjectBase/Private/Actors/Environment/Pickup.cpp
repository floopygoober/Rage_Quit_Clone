// Fill out your copyright notice in the Description page of Project Settings.


#include "Pickup.h"

#include "Components/SphereComponent.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
APickup::APickup()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(FName("Test"));
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("Mesh"));
	PickupRadius = CreateDefaultSubobject<USphereComponent>(FName("Pickup Radius"));
	RotatingMovement = CreateDefaultSubobject<URotatingMovementComponent>(FName("Rotator"));

	SetRootComponent(Root);
	Mesh->SetupAttachment(Root);
	PickupRadius->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void APickup::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void APickup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APickup::DropPickupsRandom(AActor* Dropper,
	int DropCount,
	TSubclassOf<APickup> Pickup,
	FVector SpawnLocation,
	float MinLaunchForce,
	float MaxLaunchForce)
{
	UWorld* World = Dropper->GetWorld();

	if (!World) return;

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParameters.TransformScaleMethod = ESpawnActorScaleMethod::OverrideRootScale;
	
	for (int i = 0; i < DropCount; i++)
	{
		APickup* NewPickup = World->SpawnActor<APickup>(
			Pickup,
			SpawnLocation,
			FRotator::ZeroRotator,
			SpawnParameters);

		UStaticMeshComponent* Mesh = NewPickup->Mesh;

		FVector RandomizedVector = UKismetMathLibrary::RandomUnitVectorInConeInDegrees( FVector::UpVector, 80.0f);
		
		Mesh->AddImpulse(RandomizedVector * UKismetMathLibrary::RandomFloatInRange(MinLaunchForce, MaxLaunchForce),
			NAME_None,
			true);
	}
}

