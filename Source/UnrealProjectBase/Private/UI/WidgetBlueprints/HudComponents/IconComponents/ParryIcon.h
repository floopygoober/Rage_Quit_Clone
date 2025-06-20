// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetBlueprints/HudComponents/IconComponents/AbilityIconBase.h"
#include "ParryIcon.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class UParryIcon : public UAbilityIconBase
{
	GENERATED_BODY()

	virtual void ShowAbilityCooldown_Implementation() override;
};
