// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DA_BaseBot.h"
#include "DA_ChargeBot.generated.h"

/**
 * 
 */
UCLASS()
class UNREALPROJECTBASE_API UDA_ChargeBot : public UDA_BaseBot
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float ChargeSpeed = 1000.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float KnockbackForce = 500.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float KnockbackAngleFromHorizontal = 15.0f;
};
