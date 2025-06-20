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

	// set the value of the rage bar using the rage stats of the player from a pointer to our first person character. 
	UPROPERTY()
	class APlayerCharacter* PlayerCharacter;

	UPROPERTY(EditDefaultsOnly, meta = (BindWidget))
	UProgressBar* RageBar;

	UPROPERTY(EditInstanceOnly, Category = "Supporting Image")
	class UImage* RageImage;

	// this gets called from the hud class when the widget is created.
	//TODO: replace with a rage component if that ever gets moved to one. 
	void InitWithPlayerCharacter(APlayerCharacter* inPlayerCharacter);
	
};
