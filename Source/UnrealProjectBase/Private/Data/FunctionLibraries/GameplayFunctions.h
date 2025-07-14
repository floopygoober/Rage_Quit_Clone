// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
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
	static TArray<FVector> GetPointsOnCircle(const FVector& Center, float Radius, int32 NumPoints, float ZOffset = 0.0f);
	
};


