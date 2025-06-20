// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "AbilityIconBase.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class UAbilityIconBase : public UUserWidget
{
	GENERATED_BODY()

protected:	
#pragma region Properties
	// going to be blueprint implementation until the rest of player info is in components. no C++ vars to access atm
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	UProgressBar* AbilityImg;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	UImage* KeyImg;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cooldown")
	float CooldownProgress;
#pragma endregion

#pragma region Functions
	// This will be used in the various children icons.
	// For the parry and charge its tied to anim time. For dash its tied to the actual cooldown
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Cooldown")
	void ShowAbilityCooldown();
	virtual void ShowAbilityCooldown_Implementation(){};
	//sometimes i need the {} to compile and earlier i didnt and i have no idea why
#pragma endregion
};
