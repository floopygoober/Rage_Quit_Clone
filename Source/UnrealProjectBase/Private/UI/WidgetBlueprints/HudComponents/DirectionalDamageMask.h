// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DirectionalDamageMask.generated.h"

#pragma region FORWARD_DECLARATIONS
class UHealthComponent;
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
	
	UPROPERTY() // this is a Vec 4 but the param only uses the R G channels. 
	FName DamageDirectionParamName = FName("DamageDirection");

	UPROPERTY() // clamped from 1-4
	FName DamageMaskIntensityName = FName("MaskIntensity");

	// has a default but can be set anywhere in the instance or widget class that inherits form this C++ class
	UPROPERTY(EditAnywhere, Category = "Mask Timer")
	float FadeAwayTimer = 2.0f;

	UPROPERTY(EditAnywhere, Category = "Mask Timer")
	float TimerUpdateFrequency = 0.016f;
	
	UPROPERTY(EditAnywhere, Category = "Mask Intensity")
	float CurrentMaskIntensity = 1.0f; // should be 1-4

	UPROPERTY(EditAnywhere, Category = "Mask Intensity")
	float MaxMaskIntensity = 4.0f;

	UPROPERTY(EditAnywhere, Category = "Mask Intensity")
	float MinMaskIntensity = 1.0f;

	// UPROPERTY(EditDefaultsOnly, Category = "Widget Overlay")
	// UOverlay* RootWidgetOverlay;
	
	// member vars
	float DamageTaken = 0.0f;
	float CurrentMaskAlpha = 0.0f;
	FTimerHandle TimerHandle;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player")
	APlayerCharacter* PlayerCharacter;

	// reference to our material
	UPROPERTY(EditAnywhere, Category = "DamageMask | Material")
	UMaterialInstanceDynamic* DamageMaskMaterial;

	UPROPERTY(EditAnywhere, Category = "DamageMask | Material", meta = (BindWidget))
	UMaterialInterface* BaseMaterial;

	UPROPERTY(EditAnywhere, Category = "DamageMask | Material", meta = (BindWidget))
	UImage* DamageMaskImage;

#pragma endregion

#pragma region FUNCTIONS

public:	
	virtual void NativeConstruct() override;

private:
	/*
	// SUMMARY \\
	// do the math on the damage direction from the instigator to the player
	// then convert that to match the screen coords
	// normalize the damage direction vector
	// use its x and y as the screens y and x
	*/
	UFUNCTION()
	void CalculateDamageDirection(AActor* DamagedActor, AActor* Instigator) const;

	UFUNCTION()
	void ConvertToScreenSpaceDirection(float AngleInRads) const;

	// listen to on health change functions delegate broadcast
	UFUNCTION()
	void OnPlayerTakeDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy,
	AActor* DamageCauser);

	// Function to set a timer to a defined variable length every time the player takes damage
	// the timer will decrease the alpha of the image and the power over time similar to the decay in the crosshair widget
	UFUNCTION()
	void StartDamageMaskTimer();

	UFUNCTION()
	void UpdateDamageMask();


#pragma endregion
	
};
