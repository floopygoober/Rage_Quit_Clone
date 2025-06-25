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

	//This can be called in blueprints if desired.
	virtual void SetupBindings();
	
	virtual void InitializeComponent() override;	
	
public:	

	// make a getter cuz its protected. 
	AGameStateManager* GetGameStateManager() const {return GameStateManager;}
};
