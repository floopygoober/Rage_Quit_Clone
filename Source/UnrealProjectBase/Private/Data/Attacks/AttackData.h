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
	int32 DetectionCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Positioning")
	float DetectionStartAngle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Positioning")
	float DetectionEndAngle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Positioning")
	float DetectionTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Positioning")
	FVector DetectionStartOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Positioning")
	float DetectionAngleFront;

	// ----------------------
	// Size
	// ----------------------

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Size")
	float DetectionCapsuleRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Size")
	float DetectionCapsuleLength;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Size")
	float DetectionCapsuleEndOffset;

	// ----------------------
	// Impact Params
	// ----------------------

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Impact Params")
	UImpactData* ImpactParams;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Impact Params")
	UImpactData* RageImpactParams;

	// ----------------------
	// Hookups
	// ----------------------

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hookups")
	UNiagaraSystem* TrailVFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hookups")
	UFMODEvent* Sound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hookups")
	TEnumAsByte<EDrawDebugTrace::Type> DetectionDebugType;
};
