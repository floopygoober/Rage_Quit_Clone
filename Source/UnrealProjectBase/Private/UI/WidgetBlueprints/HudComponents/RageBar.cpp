// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetBlueprints/HudComponents/RageBar.h"
#include "Actors/Characters/PlayerCharacter.h"
#include "Components/ProgressBar.h"

void URageBar::InitWithPlayerCharacter(APlayerCharacter* inPlayerCharacter)
{
	if (!inPlayerCharacter)
	{
		return; // just leave. get out. 
	}
	
	PlayerCharacter = inPlayerCharacter;

	// set value once initialized
	if (PlayerCharacter->PlayerStats->MaxRage != 0 && RageBar)
	{
		RageBar->SetPercent(PlayerCharacter->CurrentRage / PlayerCharacter->PlayerStats->MaxRage);
	}
}

// TODO: add any special fx to this so that the ui is smexi :)
// on rage used / on rage emptied and ready etc