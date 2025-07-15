// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetBlueprints/HudComponents/RageBar.h"
#include "Actors/Characters/PlayerCharacter.h"
#include "Components/ProgressBar.h"

void URageBar::RageAdded()
{
	if (RageAnimation)
	{
		PlayAnimation(RageAnimation);
	}
}


void URageBar::InitWithPlayerCharacter(APlayerCharacter* inPlayerCharacter)
{
	if (!inPlayerCharacter)
	{
		return; // just leave. get out. 
	}
	
	PlayerCharacter = inPlayerCharacter;

	if (PlayerCharacter)
	{
		PlayerCharacter->RageAdded.AddDynamic(this, &URageBar::RageAdded);
	}
	// set value once initialized
	// if (PlayerCharacter->PlayerStats->MaxRage != 0 && RageBar)
	// {
	// 	RageBar->SetPercent(PlayerCharacter->CurrentRage / PlayerCharacter->PlayerStats->MaxRage);
	// }
}

const float URageBar::GetRageBarPercent()
{
	if (PlayerCharacter)
	{
		return PlayerCharacter->CurrentRage / PlayerCharacter->PlayerStats->MaxRage;
	}
	
	return 0.0f;
}

// TODO: add any special fx to this so that the ui is smexi :)
// on rage used / on rage emptied and ready etc