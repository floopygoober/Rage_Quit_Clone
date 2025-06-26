// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BindingComponents/BindingComponentBase.h"
#include "PlayerBindingComponent.generated.h"

/**
 * 
 */
UCLASS()
class UPlayerBindingComponent : public UBindingComponentBase
{
	GENERATED_BODY()

	virtual void SetupBindings() override;
	//virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;
	
};
