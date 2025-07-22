// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetBlueprints/HudComponents/RageBanner.h"

void URageBanner::ResetAndHideBanner()
{
	if (RageEmptied != nullptr)
	{
		PlayAnimationReverse(RageEmptied, 5000.0f);
	}
	this->SetVisibility(ESlateVisibility::Collapsed);
}

void URageBanner::PlayRageUsedAnim()
{
	if (RageUsed != nullptr)
	{
		PlayAnimation(RageUsed, 1.0f);
	}
}

void URageBanner::PlayRageReadyAnim()
{
	if (RageReady != nullptr)
	{
		PlayAnimation(RageReady, 1.0f);
	}
}
