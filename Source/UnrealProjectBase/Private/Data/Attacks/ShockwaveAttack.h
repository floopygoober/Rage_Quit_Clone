// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FMODEvent.h"
#include "Engine/DataAsset.h"
#include "ShockwaveAttack.generated.h"

class UImpactData;
class UNiagaraSystem;
/**
 * 
 */
UCLASS(BlueprintType)
class UShockwaveAttack : public UDataAsset
{
	GENERATED_BODY()

public:
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sizing")
	float InitialRadius = 300.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sizing")
	float FinalRadius = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sizing")
	int ShockwaveCount = 3;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sizing")
	float StartToFinishTime = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sizing")
	FVector ShockwaveOffset = FVector(50.0f, 0.0f, -60.0f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Plugs")
	UImpactData* ShockwaveImpactParams;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Plugs")
	UNiagaraSystem* ShockwaveVFX;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Plugs")
	UFMODEvent* ShockwaveSoundEvent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Extras")
	float ImpactDecalSize = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Extras")
	UMaterialInterface* ImpactDecalMaterial;
};
