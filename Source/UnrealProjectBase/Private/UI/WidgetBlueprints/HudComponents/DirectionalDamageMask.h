// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DirectionalDamageMask.generated.h"

class UImage;
class UMaterialInstanceDynamic;

/**
 * 
 */
UCLASS()
class UDirectionalDamageMask : public UUserWidget
{
	GENERATED_BODY()

#pragma region PROPERTIES
private:
	UPROPERTY(EditDefaultsOnly, meta = (BindWidget))
	UImage* DamageMaskImg;

	UPROPERTY()
	UMaterialInstanceDynamic* DamageMaskMaterial;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player")
	APlayerCharacter* PlayerCharacter;

#pragma endregion

#pragma region FUNCTIONS
private:

public:
	
#pragma endregion
	
};
