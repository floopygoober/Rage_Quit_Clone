// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ProgressBar.h"
#include "Blueprint/UserWidget.h"
#include "RageBar.generated.h"

/**
 * basically a health bar that uses the player character instead of its health component
 */
UCLASS()
class URageBar : public UUserWidget
{
	GENERATED_BODY()

private:
#pragma region PROPERTIES
	// set the value of the rage bar using the rage stats of the player from a pointer to our first person character. 
	UPROPERTY()
	class APlayerCharacter* PlayerCharacter;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* RageBar;

	UPROPERTY(EditInstanceOnly, Category = "Supporting Image")
	class UImage* RageImage;

	UPROPERTY(Transient, EditAnywhere, Category = "Delegate Responses | Rage Gained", meta = (BindWidgetAnim))
	class UWidgetAnimation* RageAnimation;
#pragma endregion
	
#pragma region FUNCTIONS
	UFUNCTION()
	void RageAdded();

public:
	void InitWithPlayerCharacter(APlayerCharacter* inPlayerCharacter);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Getters")
	const float GetRageBarPercent();

#pragma endregion
};
