// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayFunctions.h"

#include "Kismet/KismetMathLibrary.h"

void UGameplayFunctions::DropPickupsRandom(int DropCount, TSubclassOf<APickup> Pickup, FVector SpawnLocation, float MinLaunchForce, float MaxLaunchForce)
{
	UWorld* World = GetWorld();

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
