// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetBlueprints/HudComponents/HealingFeedback.h"

#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"


void UHealingFeedback::UpdateHealingImage()
{
	const float AlphaDecrease = UpdateFrequency / FadeAwayTime; 	

	HealingImage->SetOpacity(FMath::Clamp(CurrentAlpha -= AlphaDecrease, 0.0f, 1.0f));
	
	if (CurrentAlpha <= 0.0f)
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
	}
}

void UHealingFeedback::OnHeal(const float HealthGained)
{
	CurrentAlpha = 1.0f;
	HealingImage->SetOpacity(CurrentAlpha);

	GetWorld()->GetTimerManager().SetTimer(TimerHandle,this,
											&UHealingFeedback::UpdateHealingImage,
											UpdateFrequency,
											true);
}

void UHealingFeedback::NativeConstruct()
{
	Super::NativeConstruct();

	if (!PlayerCharacter)
	{
		PlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	}

	if (PlayerCharacter != nullptr)
	{
		PlayerCharacter->GetHealthComponent()->OnHeal.AddDynamic(this, &UHealingFeedback::OnHeal);
	}

	HealingImage->SetOpacity(CurrentAlpha);
}


