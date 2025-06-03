// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DA_BaseEnemyBot.h"
#include "DA_RangedBot.generated.h"

/**
 * 
 */
UCLASS()
class UNREALPROJECTBASE_API UDA_RangedBot : public UDA_BaseEnemyBot
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float WaitBeforeMovingWaypoints = 5.0f;
};
