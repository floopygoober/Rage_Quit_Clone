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
	Stun = 1 << 3,
	ExplodePrinter = 1 << 4,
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
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsRageImpact = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EExplosionTypes ChaosExplosionType = EExplosionTypes::Radial;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Box")
	FVector BoxExtents = FVector(50.0f, 50.0f, 50.0f);
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Box")
	float ForceAngleFromHorizontal = 45.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Radial")
	float Radius = 90.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Values")
	int ExplosionDamage = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Values")
	float ChaosDamage = 75000.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Values")
	float ExplosionForce = 250.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Values")
	bool bPureVert = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Debug")
	bool bShowDebug = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pushing")
	float PushDistance = 1000.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pushing")
	float PushDuration = 3.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pushing")
	UImpactData* PushableImpactData;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Extras")
	UNiagaraSystem* ExplosionVfx;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Extras")
	UFMODEvent* SoundEvent;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera Shake")
	TSubclassOf<UCameraShakeBase> WorldCameraShake;
	// if camera is within this radius, there will be shake
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera Shake")
	float CameraShakeOuterRadius = 200.0f;
	// 0 means no falloff, 1 means falloff
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(clampmin=0.0f, clampmax=1.0f), Category = "Camera Shake")
	float CameraShakeFalloff = 0.0f;
};
