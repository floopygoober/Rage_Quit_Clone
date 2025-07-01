// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Stunable.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, Blueprintable)
class UStunable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class IStunable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ApplyStun();

	virtual void ApplyStun_Implementation()
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, "True Default apply stun");
	}
};
