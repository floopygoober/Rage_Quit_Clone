// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DirectionalDamageMask.generated.h"

#pragma region FORWARD_DECLARATIONS
class APlayerCharacter;
class UImage;
class UMaterialInstanceDynamic;
#pragma endregion
/**
 * 
 */
UCLASS()
class UDirectionalDamageMask : public UUserWidget
{
	GENERATED_BODY()

#pragma region PROPERTIES
	// reference to our material
	UPROPERTY()
	UMaterialInstanceDynamic* DamageMaskMaterial;

	UPROPERTY() // this is a Vec 4 but the param only uses the R G channels. 
	FName DamageDirectionParamName = FName("DamageDirection");

	UPROPERTY() // clamped from 1-4
	FName DamageMaskIntensityName = FName("MaskIntensity");

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player")
	APlayerCharacter* PlayerCharacter;

#pragma endregion

#pragma region FUNCTIONS
private:

public:	
	/*
	// SUMMARY \\
	// do the math on the damage direction from the instigator to the player
	// then convert that to match the screen coords
	// normalize the damage direction vector
	// use its x and y as the screens y and x
	*/
	UFUNCTION()
	void CalculateDamageDirection();

	UFUNCTION()
	void ConvertToScreenSpaceDirection();

	UFUNCTION()
	void SetShaderParamValues();

#pragma endregion
	
};
