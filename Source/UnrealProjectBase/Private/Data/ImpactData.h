// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Enums/ChaosExplosionType.h"
#include "ImpactData.generated.h"

/**
 * 
 */

enum class EChaosExplosionType : uint8;
class UNiagaraSystem;
class UFMODEvent;
UCLASS(BlueprintType)
class UImpactData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Box")
	FVector BoxExtents = FVector(0.0f, 0.0f, 0.0f);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Box")
	float ForceAngleFromHorizontal = 45.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radial")
	float Radius = 90.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Plugins")
	UFMODEvent* HitFMODEvent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Plugins")
	UNiagaraSystem* ExplosionVfx;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	bool bShowDebug = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Values")
	int ExplosionDamage = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Values")
	float ChaosDamage = 75000.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Values")
	float ExplosionForce = 500.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pushing")
	float PushForce = 30000.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pushing")
	UImpactData* PushableImpactData;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EChaosExplosionType ChaosExplosionType = EChaosExplosionType::Radial;
};
