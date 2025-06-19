 // Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetBlueprints/HudComponents/HealthBar.h"
#include "Actors/Characters/PlayerCharacter.h"
#include "Components/ProgressBar.h"


 void UHealthBar::InitWithHealthComp(UHealthComponent* InHealthComponent)
 {
 	if (!InHealthComponent) return;

 	HealthComp = InHealthComponent;

 	if (HealthComp)
 	{
 		HealthComp->OnHealthChange.AddDynamic(this, &UHealthBar::OnHealthChanged);
 		
 		MaxPlayerHealth = HealthComp->GetMaxHealth(); 		
 	}
 }

void UHealthBar::OnHealthChanged(float NewHealth)
{
 	if (HealthBar && HealthComp && MaxPlayerHealth != 0)
 	{
 		HealthBar->SetPercent(NewHealth / MaxPlayerHealth);
 	}
}
