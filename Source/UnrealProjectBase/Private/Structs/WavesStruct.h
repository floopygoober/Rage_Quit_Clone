// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WavesStruct.generated.h"
/**
 * 
 */
USTRUCT(BlueprintType)
struct FWavesStruct
{
	GENERATED_BODY()

	//array to hold the number of spawners in the wave.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TObjectPtr<AActor>> SpawnersInWave;	
};
