// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SubSystems/SubtitledAudio.h"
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
	static TArray<FVector> GetPointsOnCircle(const FVector& Center, float Radius, int32 NumPoints, float ZOffset = 0.0f);
	
	UFUNCTION(BlueprintPure)
	static int32 HashStringToInt(const FString& Input);

	UFUNCTION(BlueprintPure, meta = (DisplayName = "Equal FSubtitledAudioQueueObject"))
	static bool EqualEqual_FSubtitledAudioQueueObject(const FSubtitledAudioQueueObject& A, const FSubtitledAudioQueueObject& B)
	{
		return A == B;
	}

	UFUNCTION(BlueprintCallable, meta = (DisplayName = "PlusEqual Float (+=)"))
	static float PlusEqual_Float(float Input, const float Delta)
	{
		return Input += Delta;
	}
};


