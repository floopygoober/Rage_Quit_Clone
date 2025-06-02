// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DA_BaseBot.h"
#include "DA_RangedBot.generated.h"

/**
 * 
 */
UCLASS()
class UNREALPROJECTBASE_API UDA_RangedBot : public UDA_BaseBot
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditAnywhere, Category = "Combat")
	float TelegraphTime;
};
