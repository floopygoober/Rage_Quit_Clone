// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerHUD.generated.h"

class URageBanner;
class UHorizontalBox;
class UCrosshairWidgetBase;
class UHealthBar;
class URageBar;
class UDirectionalDamageMask;

/**
 * the player HUD class will bring together all the other components for the hud
 * with the master hud class being done here in C++ I can pass one player reference in
 * on HUD initialization and then on to the attacked widget components, which will significantly
 * cut out the "Get player character / cast" calls that ive been using in blueprints so far. 
 */
UCLASS(Abstract)
class UPlayerHUD : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	UWidgetAnimation* HUDAnimation;
	
public:
	// Reference to the crosshair widget (assign in BP - port to cpp later)
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UCrosshairWidgetBase* CrosshairWidget;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UHealthBar* HealthProgressBar;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	URageBar* RageProgressBar;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UDirectionalDamageMask* DamageMask;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UHorizontalBox* RageInfo;

	// like a transfer for our bus. some fuckass transit system we have here at GMS
	UFUNCTION(BlueprintCallable)
	void NotifyBotDied();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void EnableRageWidgets();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void DisableRageWidgets();

	UFUNCTION(BlueprintCallable)
	void EnableHUD();

	UFUNCTION(BlueprintCallable)
	void DisableHUD();

};
