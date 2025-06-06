// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CheckpointData.generated.h"
/**
 * 
 */
USTRUCT(BlueprintType)
struct FCheckpointData
{
	GENERATED_BODY()

	// for easier debug i will have a key value pairing of checkpoint id
	// and a struct holding the location, rotation, and sublevel to reload name
	// this can be stored in the game instance so when the player dies we
	// can reload everything. 
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Location;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator Rotation;
	// todo add a tooltip that specifies this is specifically
	// a file path to speed up load times
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Tooltip="Specify Literal names of sublevels to load for this checkpoint"))
	TArray<FString> SubLevelsToLoad;

	// default constructor
	FCheckpointData()
		: Location(FVector::ZeroVector)
		, Rotation(FRotator::ZeroRotator)
		, SubLevelsToLoad()
	{}
};
