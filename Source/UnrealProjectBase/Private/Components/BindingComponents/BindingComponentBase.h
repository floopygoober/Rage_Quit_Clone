// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Managers/GameStateManager.h"
#include "BindingComponentBase.generated.h"

UCLASS(Abstract, meta=(BlueprintSpawnableComponent))
class UBindingComponentBase : public UActorComponent
{
	GENERATED_BODY()

protected:
	//GSM property
	UPROPERTY(BlueprintReadOnly, Category = "GSM")
	AGameStateManager* GameStateManager;
	
	virtual void InitializeComponent() override;

	// make a getter cuz its protected. 
	AGameStateManager* GetGameStateManager() const;

	//may not need this and can just set up bindings in initialize. 
	virtual void SetupBindings();
	
public:	
	// Sets default values for this component's properties
	UBindingComponentBase();
};
