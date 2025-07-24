// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CrosshairWidgetBase.generated.h"

/**
 * 
 */
UCLASS()
class UCrosshairWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	// called in bp at the moment to "charge up" the crosshair. used for a lerp or smth, calls tied to players on death.
	// default value of 15% 
	UFUNCTION(BlueprintCallable)
	void AddCrosshairProgression(float Amount = -1.0); // use the default value. 

protected:
	// need to use native tick to handle the lerping of scale and color with each frame
	//virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	//the crosshiar img
	UPROPERTY(meta = (BindWidget))
	class UImage* CrosshairImage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crosshair Effects")
	float DefaultChargeAmount = 0.15f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crosshair Effects")
	float MaxScale = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crosshair Effects")
	float DecaySpeed = 0.6f; // ratio for how fast the decay takes. higher = faster

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crosshair Effects")
	float ChargeDecayDelay = 3.0f; // how long between kills it takes before the decay kicks in (seconds)

	// internal tracking values 
	float CrosshairCharge = 0.0f;
	float TimeSinceLastCharge = 0.0f;

	virtual void BeginDestroy() override;

private:
	FTimerHandle DecayTimerHandle;
	void UpdateCrosshairDecay();
	void UpdateCrosshairVisuals() const;
};
