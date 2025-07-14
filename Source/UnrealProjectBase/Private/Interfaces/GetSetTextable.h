// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GetSetTextable.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, Blueprintable)
class UGetSetTextable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class IGetSetTextable : public IInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "GetSetTextable")
	FText GetText();
	// FText GetText_Implementation() { return FText::GetEmpty(); }
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "GetSetTextable")
	void SetText(const FText& NewText);
	// void SetText_Implementation(const FText& NewText);
};
