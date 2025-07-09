// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Data/ImpactData.h"
#include "AttackData.generated.h"

namespace EDrawDebugTrace
{
	enum Type : int;
}

class UFMODEvent;
class UNiagaraSystem;
/**
 * 
 */
UCLASS()
class UNREALPROJECTBASE_API UAttackData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:

	// ----------------------
	// Positioning
	// ----------------------

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Positioning")
	int32 DetectionCount = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Positioning")
	float DetectionStartAngle = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Positioning")
	float DetectionEndAngle = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Positioning")
	float DetectionTime = 0.2f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Positioning")
	FVector DetectionStartOffsetFromCam = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Positioning")
	float DetectionAngleFromHorizon = 0.0f;

	// ----------------------
	// Size
	// ----------------------

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Size")
	float DetectionCapsuleRadius = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Size")
	float DetectionCapsuleLength = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Size")
	float DetectionCapsuleEndLength = 1.0f;

	// ----------------------
	// Impact Params
	// ----------------------

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Impact Params")
	UImpactData* ImpactParams;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Impact Params")
	UImpactData* RageImpactParams;

	// ----------------------
	// Extras
	// ----------------------

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Extras | Decal")
	float ImpactDecalSize = 100.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Extras | Decal")
	float DecalLifetime = 10.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Extras | Decal")
	float DecalFadeTime = 3.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Extras | Decal")
	UMaterialInterface* ImpactDecalMaterial;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Extras")
	UNiagaraSystem* TrailVFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Extras")
	UFMODEvent* Sound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Extras")
	float FreezeFrameDuration = 0.1f;

	// DEBUG
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	TEnumAsByte<EDrawDebugTrace::Type> DetectionDebugType;
	
};
