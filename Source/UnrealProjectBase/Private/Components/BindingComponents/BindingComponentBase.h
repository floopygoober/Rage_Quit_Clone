// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Managers/GameStateEventBus.h"
#include "BindingComponentBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSetupBPBindings);

UCLASS(Abstract, meta=(BlueprintSpawnableComponent))
class UBindingComponentBase : public UActorComponent
{
	GENERATED_BODY()

protected:
	//GSM property
	UPROPERTY(BlueprintReadOnly, Category = "GSM")
	AGameStateEventBus* GameStateBus;

	UBindingComponentBase();
	
	virtual void InitializeComponent() override;	
	
	//This can be called in blueprints if desired.
	UFUNCTION(BlueprintCallable, Category = "Init Bindings")
	virtual void SetupBindings();

public:	
	UPROPERTY(BlueprintAssignable, Category = "Init Bindings")
	FSetupBPBindings OnSetupBindings;
	
	// make a getter cuz its protected. 
	AGameStateEventBus* GetGameStateManager() const {return GameStateBus;}
};
