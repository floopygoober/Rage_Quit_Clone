// Fill out your copyright notice in the Description page of Project Settings.


#include "Orb.h"

#include "Kismet/GameplayStatics.h"


// Sets default values
AOrb::AOrb()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AOrb::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AOrb::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!Player) return;

	if (GetGameTimeSinceCreation() <= 1.0f) return;
	
	CurrentLerpRate += DeltaTime / TotalTravelTime;

	const FVector Location = GetActorLocation();
	const FVector PlayerLocation = Player->GetActorLocation();


	SetActorLocation(FMath::Lerp(Location, PlayerLocation, CurrentLerpRate));
	
	if (FVector::DistSquared(Location, PlayerLocation) <= 1000) 
		Pickup(Player);
}

void AOrb::DropOrbs(AActor* Dropper,
	int DropCount,
	TSubclassOf<APickup> Pickup,
	FVector SpawnLocation,
	float MinLaunchForce,
	float MaxLaunchForce)
{
	if (!Dropper || !Pickup) return;
	
	UWorld* World = Dropper->GetWorld();
	
	if (!World) return;
	
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParameters.TransformScaleMethod = ESpawnActorScaleMethod::OverrideRootScale;
	
	for (int i = 0; i < DropCount; i++)
	{
		AOrb* NewOrb = World->SpawnActor<AOrb>(
			Pickup,
			SpawnLocation,
			FRotator::ZeroRotator,
			SpawnParameters);

		// add force to orb
		FVector RandomConeVector = FMath::VRandCone(FVector::UpVector, 0.8f);
		const float Force = FMath::RandRange(MinLaunchForce, MaxLaunchForce);
		UStaticMeshComponent* NewOrbMesh = NewOrb->PickupMesh;
		NewOrbMesh->AddImpulse(RandomConeVector * Force,
			NAME_None,
			true);

		// add random torque to orb
		const FVector RandomVector = FMath::VRand() * NewOrb->RotationalVelocity;
		NewOrb->RotatingMovement->RotationRate = RandomVector.Rotation();
		
		NewOrb->Player = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(NewOrb->GetWorld(), 0));
	}
}


