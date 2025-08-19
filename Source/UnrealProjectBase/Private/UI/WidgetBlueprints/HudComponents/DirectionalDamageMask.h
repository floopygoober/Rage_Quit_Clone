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
	
	UPROPERTY() // this is a Vec4 but the param only uses the R G channels. 
	FName DamageDirectionParamName = FName("DamageDirection");

	UPROPERTY() // values for this param are clamped from 1-4
	FName DamageMaskIntensityName = FName("MaskIntensity");

	// This is how long it takes for the timer to fade away unless player is on low health and min alpha gets set higher.
	// Fade away will start immediately after taking damage. 
	UPROPERTY(EditAnywhere, Category = "Mask Timer")
	float FadeAwayTimer = 2.5f;

	UPROPERTY(EditAnywhere, Category = "Mask Timer", meta = (ToolTip="The tick rate of the timer. how often it calls it self on loop."))
	float TimerUpdateFrequency = 0.016f;
	
	UPROPERTY(EditAnywhere, Category = "Mask Intensity", meta = (ToolTip = "The intensity of the damage mask which is a exponent. Clamped under the hood from 1-4"))
	float CurrentMaskIntensity = 1.0f; // should be 1-4

#pragma region MEMBER VARIABLES
	float PlayerLowHealthThreshold = 10.0f;
	float DamageTaken = 0.0f;
	float CurrentMaskAlpha = 0.0f;
	float MinAlpha = 0.0f;
	float MinMaskIntensity = 2.0f;
	float MaxMaskIntensity = 4.0f;
	FTimerHandle TimerHandle;
	
#pragma endregion
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player")
	APlayerCharacter* PlayerCharacter;

	// the material we actually manipulate.
	UPROPERTY()
	UMaterialInstanceDynamic* DamageMaskMaterial;

	UPROPERTY(EditAnywhere, Category = "DamageMask | Material")
	UMaterialInterface* BaseMaterial;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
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
	void CalculateDamageDirection(AActor* PlayerActor, AActor* Instigator);

	UFUNCTION()
	void ConvertToScreenSpaceDirection(float AngleInRads);

	// listen to on health change functions delegate broadcast
	UFUNCTION()
	void OnPlayerTakeDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy,
	AActor* DamageCauser);

	UFUNCTION()
	void UpdateDamageMask();

	UFUNCTION()
	void OnPlayerHealthBroadcasted(float CurrentPlayerHealth);

	UFUNCTION(BlueprintCallable)
	void ClearDamageMask(float HealthAmount);
#pragma endregion
	
};
