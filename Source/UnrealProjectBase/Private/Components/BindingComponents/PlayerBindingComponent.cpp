// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/BindingComponents/PlayerBindingComponent.h"

#include "Actors/Characters/PlayerCharacter.h"

void UPlayerBindingComponent::SetupBindings()
{
	Super::SetupBindings();
	//register the player to bus delegates
	if (GameStateBus)
	{
		//get the owner (player) and use it to register to the bus delegates
		if (APlayerCharacter* Player = Cast<APlayerCharacter>(GetOwner()))
		{
			// listen for killed robots
			GameStateBus->OnBotDeath.AddUniqueDynamic(Player, &APlayerCharacter::HandleDeadBot);
		}
	}
}

// clean up the bindings you made in the player
void UPlayerBindingComponent::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	Super::OnComponentDestroyed(bDestroyingHierarchy);
	 if (GameStateBus)
	 {
		 if (APlayerCharacter* Player = Cast<APlayerCharacter>(GetOwner()))
		 {
			 GameStateBus->OnBotDeath.RemoveDynamic(Player, &APlayerCharacter::HandleDeadBot);
		 }
	 }	
}
