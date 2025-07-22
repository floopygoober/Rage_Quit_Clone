// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RageBanner.generated.h"

class UImage;
class UTextBlock;
/**
 *  literally just using this so i can reference it in the hud class,
 *  may expand on its code later but for now its just a widget with animations
 */
UCLASS()
class URageBanner : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Animations")
	UWidgetAnimation* RageUsed;

	UPROPERTY(BlueprintReadWrite, Category = "Animations")
	UWidgetAnimation* RageReady;

	UPROPERTY(BlueprintReadWrite, Category = "Animations")
	UWidgetAnimation* RageEmptied;

	UFUNCTION(BlueprintCallable)
	void ResetAndHideBanner();

	UFUNCTION(BlueprintCallable)
	void PlayRageUsedAnim();

	UFUNCTION(BlueprintCallable)
	void PlayRageReadyAnim();
	
protected:
	UPROPERTY(EditInstanceOnly, Category = "Text", meta = (BindWidget))
	UTextBlock* RageText;

	UPROPERTY(EditInstanceOnly, Category = "Text", meta = (BindWidget))
	UTextBlock* BannerText;

	UPROPERTY(EditInstanceOnly, Category = "Images", meta = (BindWidget))
	UImage* Banner;
	UPROPERTY(EditInstanceOnly, Category = "Images", meta = (BindWidget))
	UImage* RageReadyImg;
	UPROPERTY(EditInstanceOnly, Category = "Images", meta = (BindWidget))
	UImage* RageUsedImg;
};
