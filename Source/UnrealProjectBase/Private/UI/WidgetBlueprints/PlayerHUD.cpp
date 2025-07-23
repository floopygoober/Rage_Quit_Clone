#pragma once

#include "PlayerHUD.h"

#include "Components/HorizontalBox.h"
#include "HudComponents/CrosshairWidgetBase.h"
#include "HudComponents/RageBanner.h"

void UPlayerHUD::NotifyBotDied()
{
	if (CrosshairWidget)
	{
		CrosshairWidget->AddCrosshairProgression();
	}
}