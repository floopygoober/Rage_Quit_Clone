// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Managers/GameStateManager.h"
#include "BindingComponentBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSetupBPBindings);

UCLASS(Abstract, meta=(BlueprintSpawnableComponent))
class UBindingComponentBase : public UActorComponent
{
	GENERATED_BODY()

protected:
	//GSM property
	UPROPERTY(BlueprintReadOnly, Category = "GSM")
	AGameStateManager* GameStateManager;

	UBindingComponentBase();
	
	virtual void InitializeComponent() override;	
	
public:	

	//This can be called in blueprints if desired.
	UFUNCTION(BlueprintCallable, Category = "Init Bindings")
	virtual void SetupBindings();

	UPROPERTY(BlueprintAssignable, Category = "Init Bindings")
	FSetupBPBindings OnSetupBindings;
	
	// make a getter cuz its protected. 
	AGameStateManager* GetGameStateManager() const {return GameStateManager;}
};
