// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ImpactData.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EExplosionTypes : uint8
{
	Radial = 0 UMETA(DisplayName = "Radial"),
	Box = 1 UMETA(DisplayName = "Box")
};

UENUM(BlueprintType, meta=(Bitflags, UseEnumValuesAsMaskValuesInEditor="true"))
enum class EExplosionActionFlags : uint8
{
	None = 0,
	Damage = 1 << 0,
	Push = 1 << 1,
	Explosion = 1 << 2,
	Instakill = 1 << 3,
};

class UNiagaraSystem;
class UFMODEvent;
UCLASS(BlueprintType)
class UImpactData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (Bitmask, BitmaskEnum="EExplosionActionFlags"))
	uint8 ExplosionActions = 7;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EExplosionTypes ChaosExplosionType = EExplosionTypes::Radial;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Box")
	FVector BoxExtents = FVector(0.0f, 0.0f, 0.0f);
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Box")
	float ForceAngleFromHorizontal = 45.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radial")
	float Radius = 90.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Plugins")
	UFMODEvent* HitFMODEvent;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Plugins")
	UNiagaraSystem* ExplosionVfx;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Debug")
	bool bShowDebug = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Values")
	int ExplosionDamage = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Values")
	float ChaosDamage = 75000.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Values")
	float ExplosionForce = 500.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pushing")
	float PushDistance = 500.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pushing")
	float PushDeceleration = 500.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pushing")
	float PushInitialSpeed = 500.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pushing")
	UImpactData* PushableImpactData;
};
