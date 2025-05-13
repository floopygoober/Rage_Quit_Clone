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
	float WidthAngle = 45.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Radius = 500.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CentralSphereRadius;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	uint8 BoxCount = 5;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UImpactData* BoxImpactData;
};
