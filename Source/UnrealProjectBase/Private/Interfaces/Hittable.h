// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Hittable.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, Blueprintable)
class UHittable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class IHittable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void OnHit(FVector HitLocation);
	virtual void OnHit_Implementation(FVector HitLocation);
};

inline void IHittable::OnHit_Implementation(FVector HitLocation)
{
}
