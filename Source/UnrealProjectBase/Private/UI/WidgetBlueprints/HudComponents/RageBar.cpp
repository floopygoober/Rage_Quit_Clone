// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetBlueprints/HudComponents/RageBar.h"
#include "Actors/Characters/PlayerCharacter.h"
#include "Animation/WidgetAnimation.h"
#include "Components/ProgressBar.h"

void URageBar::RageAdded()
{
	if (RageAnimation && !this->IsAnimationPlaying(RageAnimation))
	{
		PlayAnimation(RageAnimation);
	}
	RageBar->SetPercent(GetRageBarPercent());
}


void URageBar::InitWithPlayerCharacter(APlayerCharacter* InPlayerCharacter)
{
	if (!InPlayerCharacter)
	{
		return; // just leave. get out. 
	}
	
	PlayerCharacter = InPlayerCharacter;

	if (PlayerCharacter)
	{
		PlayerCharacter->RageAdded.AddDynamic(this, &URageBar::RageAdded);
	}
}

float URageBar::GetRageBarPercent()
{
	if (PlayerCharacter)
	{
		return PlayerCharacter->CurrentRage / PlayerCharacter->PlayerStats->MaxRage;
	}
	
	return 0.0f;
}