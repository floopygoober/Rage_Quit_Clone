// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/HealthComponent.h"
#include "HealthBar.generated.h"

/**
 * Come back to this, rage bar and health bar realistically could be the same thing? one needs FPC* the other needs HealthComp* so maybe not. 
 */
UCLASS()
class UHealthBar : public UUserWidget
{
	GENERATED_BODY()

public:

	//this needs to match the health components delegate signature to work
	UFUNCTION()
	void OnHealthChanged(float NewHealth);

	UPROPERTY()
	UHealthComponent* HealthComp;	

	// using BindWidget means that we will have to bind a progress bar with the same name for the blueprint to compile. 
	UPROPERTY(EditDefaultsOnly, meta = (BindWidget))
	UProgressBar* HealthBar;

	// Instance editable slot for a supporting image that compliments the Value related to the progress bar
	// It can be optional but this way aligning them in UMG editor is easier and we can tie delegates from this class to call FX on the image as well.
	// this way the image only really needs to know about its own animations and the Health bar can dictate when it uses them to avoid an extra player*
	UPROPERTY(EditInstanceOnly, Category = "Supporting Image")
	class UImage* HealthImage;

	UPROPERTY()
	float MaxPlayerHealth;

	// Gets the health component from the player correct ussage in the player.cpp after creating the hud
	void InitWithHealthComp(UHealthComponent* InHealthComponent);
};
