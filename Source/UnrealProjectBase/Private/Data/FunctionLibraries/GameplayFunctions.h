// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Environment/Pickup.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayFunctions.generated.h"

/**
 * 
 */
UCLASS()
class UNREALPROJECTBASE_API UGameplayFunctions : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void DropPickupsRandom(int DropCount, TSubclassOf<APickup> Pickup, FVector SpawnLocation, float MinLaunchForce = 50.0f, float MaxLaunchForce = 150.0f);
};
