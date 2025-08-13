#pragma once

#include "PlayerHUD.h"
#include "HudComponents/CrosshairWidgetBase.h"

void UPlayerHUD::NotifyBotDied()
{
	if (CrosshairWidget)
	{
		CrosshairWidget->AddCrosshairProgression();
	}
}

void UPlayerHUD::EnableHUD()
{
	if (HUDAnimation)
	{
		PlayAnimationReverse(HUDAnimation, 1.0f, false);		
	}
}

void UPlayerHUD::DisableHUD()
{
	if (HUDAnimation)
	{
		PlayAnimationForward(HUDAnimation, 1.0f, false);
	}
}

