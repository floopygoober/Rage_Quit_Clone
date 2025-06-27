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
