// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ProgressBar.h"
#include "Blueprint/UserWidget.h"
#include "RageBar.generated.h"

#pragma region FORWARD_DECLARATIONS
class APlayerCharacter;
class UImage;
class UWidgetAnimation;
#pragma endregion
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
	APlayerCharacter* PlayerCharacter;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* RageBar;

	UPROPERTY(EditInstanceOnly, Category = "Supporting Image")
	UImage* RageImage;

	UPROPERTY(Transient, EditAnywhere, Category = "Delegate Responses | Rage Gained", meta = (BindWidgetAnim))
	UWidgetAnimation* RageAnimation;

	UPROPERTY(Transient, EditAnywhere, Category = "Delegate Responses | Rage Activated", meta = (BindWidgetAnim))
	UWidgetAnimation* RageActivated;
#pragma endregion
	
#pragma region FUNCTIONS
	UFUNCTION()
	void RageAdded();

	UFUNCTION()
	void RageActive();

	UFUNCTION()
	void RageFinished();
	
public:
	void InitWithPlayerCharacter(APlayerCharacter* InPlayerCharacter);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Getters")
	float GetRageBarPercent();

#pragma endregion
};
