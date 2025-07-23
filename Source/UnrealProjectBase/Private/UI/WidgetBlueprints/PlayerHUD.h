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

#pragma region OldLayout


	/*
	 * TODO: ADD CORRESPONDING WIDGET COMPONENT CLASSES FOR MAIN HUD CLASS TO PASS PLAYER* INTO
	 * 
	 */
	
	// ````````````````these classes don't exist yet but will shortly``````````````````` \\

	// the rage bar will also have the banner warning sign for when rage is ready telling you to press R
	// UPROPERTY(EditAnywhere, meta = (BindWidget))
	// class URageBar* RageBar;

	// Crosshair widget will have the circular radial slider tied to charge% and within it the crosshair
	// with kill indicator
	// UPROPERTY(EditAnywhere, meta = (BindWidget))
	// class UCrosshair* Crosshair;

	// the 3 ability icons who are children of type UAbilityCooldownWidget
	// UPROPERTY(EditAnywhere, meta = (BindWidget))
	// class UAbilityCooldownWidget* DashWidget;
	//
	// UPROPERTY(EditAnywhere, meta = (BindWidget))
	// class UAbilityCooldownWidget* HeavyAttackWidget;
	//
	// UPROPERTY(EditAnywhere, meta = (BindWidget))
	// class UAbilityCooldownWidget* ParryWidget;


	// we also need to store a ptr to the firstperson character (the owner of this hud)
	// so that we can access the player character's components
	// this lets uss pass refs into the widget vars so they can set their cooldowns.
	// 
	// APlayerCharacter* PlayerCharacter;

	// im now realizing this will take more than the time I have available today so im going to
	// do the you're fired screenflash for now then come back to making each component. 
#pragma endregion
};
