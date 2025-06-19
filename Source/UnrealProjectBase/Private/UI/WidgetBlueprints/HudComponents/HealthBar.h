// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/Image.h"
#include "Components/HealthComponent.h"
#include "HealthBar.generated.h"

/**
 * 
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
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UProgressBar* HealthBar;

	// A slot to Insert an image tied that will be displayed beside the health bar.
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* HealthImage;

	UPROPERTY()
	float MaxPlayerHealth;

	// Gets the health component from the player correct ussage in the player.cpp after creating the hud
	void InitWithHealthComp(UHealthComponent* InHealthComponent);
};
