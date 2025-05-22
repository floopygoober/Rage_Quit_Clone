// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MaterialImpactMasterList.generated.h"

class UNiagaraSystem;
/**
 * 
 */
UCLASS()
class UMaterialImpactMasterList : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemies")
	UNiagaraSystem* RangedEnemy;
};
