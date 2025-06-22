// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DA_BaseEnemyBot.h"
#include "DA_ChargeBot.generated.h"

/**
 * 
 */
UCLASS()
class UNREALPROJECTBASE_API UDA_ChargeBot : public UDA_BaseEnemyBot
{
	GENERATED_BODY()

public:
	// --- ChargeBot ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Charging")
	float ChargeSpeed = 1000.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Charging")
	float KnockbackForce = 500.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Charging")
	float KnockbackAngleFromHorizontal = 15.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Charging")
	float MaxChargeTime = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds|Charging")
	UFMODEvent* FootstepEvent;
};
