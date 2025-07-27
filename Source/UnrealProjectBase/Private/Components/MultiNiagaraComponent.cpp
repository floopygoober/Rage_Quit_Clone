// Fill out your copyright notice in the Description page of Project Settings.


#include "MultiNiagaraComponent.h"


// Sets default values for this component's properties
UMultiNiagaraComponent::UMultiNiagaraComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UMultiNiagaraComponent::ActivateWithSystem(const int SystemIndex)
{
	if (Systems.IsValidIndex(SystemIndex) && Systems[SystemIndex])
	{
		SetAsset(Systems[SystemIndex]);
		Activate();
	}
}

