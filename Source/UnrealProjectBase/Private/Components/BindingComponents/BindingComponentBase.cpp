// Fill out your copyright notice in the Description page of Project Settings.

#include "Components/BindingComponents/BindingComponentBase.h"

// usage and concept
// Use the initialize component as the "begin play" for the component
// Components initialize before any Actor beginplay fires off letting us register to our game state Event bus
// The Binding Component will hold a reference to the GameStateManager so that we can then use that as a
// master Bus that can be expanded on to broadcast events to listening actors.
// the owner of the component Will be the one that fires its own events for the GSM to listen too so for example
// On death in the base bot would trigger, the owning bot would listen to that and then have its own event that fires off to the
// GSM which then in turn would trigger its own delegate to broadcast to the player listening for Bot Death events which completely decouples everything.
// this way the health component only really talks to the owning actor, the owning actor has been signed up through this binding component and talks to the GSM
// Then the GSM can fire its own delegate off for any listeners out there. 

void UBindingComponentBase::SetupBindings()
{
}

// Sets default values for this component's properties
UBindingComponentBase::UBindingComponentBase()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
}

// the components "begin play" but this fires off before any begin play letting us have a propper order for subscribing to delegates. 
void UBindingComponentBase::InitializeComponent()
{
	Super::InitializeComponent();

	//get a reference to our gameStateManager and store that so the children can call it.
	if (const UWorld* World = GetWorld())
	{
		//can crash if the cast fails so wrap it like this. 
		if (GameStateManager = Cast<AGameStateManager>(World->GetGameState()))
		{
			//this may be redundant
			if (GameStateManager)
			{
				SetupBindings();	
			}			
		}		
	}
}

AGameStateManager* UBindingComponentBase::GetGameStateManager() const
{

	return nullptr; //replace with real return - just here to compile code. 
}
