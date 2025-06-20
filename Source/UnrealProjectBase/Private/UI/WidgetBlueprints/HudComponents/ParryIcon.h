// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetBlueprints/HudComponents/AbilityIconBase.h"
#include "ParryIcon.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class UParryIcon : public UAbilityIconBase
{
	GENERATED_BODY()

	UPROPERTY(eDITaNYWHERE, BlueprintReadWrite, Category = "Cooldown")
	UAnimMontage* ParryMontage;
	
	virtual void ShowAbilityCooldown_Implementation() override;
};
