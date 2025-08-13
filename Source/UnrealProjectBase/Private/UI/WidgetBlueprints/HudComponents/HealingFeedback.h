// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Characters/PlayerCharacter.h"
#include "Blueprint/UserWidget.h"
#include "Components/HealthComponent.h"
#include "HealingFeedback.generated.h"

class UImage;
/**
 *  basically going to work the same as the damage mask but green on health gained event. 
 */
UCLASS()
class UHealingFeedback : public UUserWidget
{
	GENERATED_BODY()
#pragma region PROPERTIES
	UPROPERTY(EditInstanceOnly, Category = "FadeAway Timer")
	float FadeAwayTime = 1.5f;

	UPROPERTY(EditInstanceOnly, Category = "Healing Image", meta = (BindWidget))
	TObjectPtr<UImage> HealingImage;

	UPROPERTY(EditAnywhere, Category = "PlayerReference")
	TObjectPtr<APlayerCharacter> PlayerCharacter;

	FTimerHandle TimerHandle;
	float UpdateFrequency = 0.016f;
	float CurrentAlpha = 0.0f;
#pragma endregion

#pragma region FUNCTIONS
	UFUNCTION()
	void UpdateHealingImage();

	UFUNCTION()
	void OnHeal(const float HealthGained);

	virtual void NativeConstruct() override;
	
#pragma endregion
};
