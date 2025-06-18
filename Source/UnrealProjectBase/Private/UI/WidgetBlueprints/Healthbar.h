// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Healthbar.generated.h"

/**
 * 
 */
UCLASS()
class UHealthbar : public UUserWidget
{
	GENERATED_BODY()

protected:
	//this needs to match the health components delegate signature to work
	UFUNCTION()
	void OnHealthChanged(float CurrentHealth, float MaxHealth);

	//point to the health component in the player. 
	UPROPERTY()
	class UHealthComponent* HealthComponent;
	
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
