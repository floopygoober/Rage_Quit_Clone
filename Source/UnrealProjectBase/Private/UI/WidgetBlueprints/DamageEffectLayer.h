// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Actors/Characters/PlayerCharacter.h"
#include "DamageEffectLayer.generated.h"

/**
 * 
 */
UCLASS()
class UNREALPROJECTBASE_API UDamageEffectLayer : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APlayerCharacter* PlayerCharacter;

	UFUNCTION(BlueprintCallable)
	FVector2D GetScreenSpaceOfWorldEvent(AActor* Actor, const FVector& CauserLocation) const;
};
