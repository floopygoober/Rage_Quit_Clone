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
	
	// member vars
	float DamageTaken = 0.0f;
	float CurrentMaskIntensity = 1.0f; // should be 1-4
	float CurrentMaskAlpha = 0.0f;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player")
	APlayerCharacter* PlayerCharacter;

	// reference to our material
	UPROPERTY(BlueprintReadWrite, Category = "DamageMask")
	UMaterialInstanceDynamic* DamageMaskMaterial;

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
	void CalculateDamageDirection(AActor* DamagedActor, AActor* InstigatedBy, float Damage);

	UFUNCTION()
	void ConvertToScreenSpaceDirection(float AngleInRads) const;

	UFUNCTION()
	void SetShaderParamValues(const FVector4& DamageDirection) const;

	// listen to on health change functions delegate broadcast
	UFUNCTION()
	void OnPlayerTakeDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy,
	AActor* DamageCauser);

#pragma endregion
	
};
