// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BindingComponents/BindingComponentBase.h"
#include "BotDeathBindingComponent.generated.h"

/**
 * Used to sign up any ai that inherits from base bot to the OnBotDeath Delegate in the GSM so that the player hud can listen. 
 */
UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UBotDeathBindingComponent : public UBindingComponentBase
{
	GENERATED_BODY()
	
};
