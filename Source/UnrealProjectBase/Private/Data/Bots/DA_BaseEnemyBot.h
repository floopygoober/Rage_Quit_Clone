// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DA_BaseBot.h"
#include "Interfaces/Stunable.h"
#include "DA_BaseEnemyBot.generated.h"

/**
 * 
 */
UCLASS()
class UNREALPROJECTBASE_API UDA_BaseEnemyBot : public UDA_BaseBot, public IStunable
{
	GENERATED_BODY()

public:
	// --- Vision ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vision")
	float AttackRange = 100.0f;
	
	// --- Combat ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float AttackDamage = 5.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float StunTime = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float TimeBetweenAttacks = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	UCurveFloat* HealthDropsCurveFloat;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	UCurveFloat* HealthDropsCurveFloat_Rage;

	// --- Sounds ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sounds")
	UFMODEvent* DamageSound;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sounds")
	UFMODEvent* AttackSound;

	// --- Animations ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animations")
	TArray<UAnimMontage*> AttackAnimations;

	UFUNCTION(BlueprintCallable)
	virtual void ApplyStun_Implementation() override;
};

inline void UDA_BaseEnemyBot::ApplyStun_Implementation()
{
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "enemy Robot default implementation of ApplyStun");
}
