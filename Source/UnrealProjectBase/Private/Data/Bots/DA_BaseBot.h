// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DA_BaseBot.generated.h"

class UImpactData;
class AOrb;
class UNiagaraSystem;
class UFMODEvent;

/**
 * 
 */
UCLASS()
class UNREALPROJECTBASE_API UDA_BaseBot : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	
	// --- Vision ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vision")
	float MaxAwarenessRange = 2000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vision")
	float MaxAgroRange = 1500.0f;

	// --- Polling Rates ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Polling Rates")
	float PollingRateAgro = 0.25f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Polling Rates")
	float PollingRateAware = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Polling Rates")
	float PollingRateUnaware = 1.0f;

	// --- Movement ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float MoveSpeed = 650.0f;

	// --- Chaos Explosion ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chaos")
	UImpactData* OnDeathCollisionImpactData;
	
	// --- Sounds ---	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sounds")
	UFMODEvent* DeathSound;
	
	// --- Animations ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animations")
	TArray<UAnimMontage*> IdleAnimations;

	// --- Debug ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Debug")
	TEnumAsByte<EDrawDebugTrace::Type> VisibilityLineTrace = EDrawDebugTrace::None;
};
