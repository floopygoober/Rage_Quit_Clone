// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SmashAttackData.generated.h"

/**
 * 
 */
class UImpactData;
UCLASS(BlueprintType)
class USmashAttackData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float WidthAngleDeg = 45.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Length = 500.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int BoxCount = 5;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BoxHeight = 50.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float HeightFromGround = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float TimeBetweenBoxes = 0.1f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool OnGround = true;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UImpactData* BoxImpactData;
}; 