// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetBlueprints/HudComponents/IconComponents/AbilityIconBase.h"
#include "DashIcon.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class UDashIcon : public UAbilityIconBase
{
	GENERATED_BODY()

	virtual void ShowAbilityCooldown_Implementation() override;	
};
