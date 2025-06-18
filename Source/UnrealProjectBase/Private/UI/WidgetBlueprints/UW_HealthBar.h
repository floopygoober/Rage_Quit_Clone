// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UW_HealthBar.generated.h"

/**
 * The class is abstracted so we dont implement directly from the C++ class
 * allowing us to make more changes in the UMG editor in engine.
 */
UCLASS(Abstract)
class UUW_HealthBar : public UUserWidget
{
	GENERATED_BODY()

public:
	//	Update the slider with the current health / max health to return a 0-1 value
	void SetHealth(float CurrentHealth, float MaxHealth);

	// using BindWidget means that we will have to bind a progress bar with the same name for the blueprint to compile. 
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	class UProgressBar* HealthBar;

	// A slot to Insert an image tied that will be displayed beside the health bar.
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	class UImage* HealthImage;
};
