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

	// --- Hitting things after death ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PostDeathHit")
	UImpactData* OnDeathCollisionImpactData;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PostDeathHit")
	float StickToWallsChance = 0.8f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PostDeathHit")
	float DecalSize = 100.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PostDeathHit")
	float DecalLifespan = 10.0f;

	// --- Sounds --- 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sounds")
	UFMODEvent* DeathSound;
	
	// --- Voice ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice")
	FString RobotName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice")
	TObjectPtr<UDataTable> DataTable;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice", meta = (RowType="/Script/UMG.RichTextStyleRow"))
	TObjectPtr<UDataTable> RobotRichTextStylesheet;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice")
	float DeathLineAttemptChance = 0.1f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice")
	float AttackLineAttemptChance = 0.05f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice")
	float AggroLineAttemptChance = 0.1f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice")
	TArray<FName> DeathLines;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice")
	TArray<FName> AttackLines;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voice")
	TArray<FName> AggroLines;
	
	// --- Animations ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animations")
	TArray<UAnimMontage*> IdleAnimations;

	// --- Debug ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Debug")
	TEnumAsByte<EDrawDebugTrace::Type> VisibilityLineTrace = EDrawDebugTrace::None;
};
