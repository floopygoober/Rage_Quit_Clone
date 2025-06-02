// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DA_BaseBot.generated.h"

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
	
	// --- Combat ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vision")
	float AttackRange = 100.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float AttackDamage = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float TimeBetweenAttacks = 1.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float StunTime = 1.0f;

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

	// --- Sounds ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sounds")
	UFMODEvent* StunnedSound;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sounds")
	UFMODEvent* AttackSound;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sounds")
	UFMODEvent* TelegraphSound;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sounds")
	UFMODEvent* DeathSound;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sounds")
	UFMODEvent* DamageSound;

	// --- VFX ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX")
	UNiagaraSystem* StunParticleSystem;

	// --- Animations ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animations")
	TArray<UAnimMontage*> IdleAnimations;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animations")
	TArray<UAnimMontage*> AttackAnimations;

	// --- Debug ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Debug")
	TEnumAsByte<EDrawDebugTrace::Type> LineTraceVisibility = EDrawDebugTrace::None;
};
