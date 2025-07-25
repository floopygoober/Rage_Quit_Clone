 // Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetBlueprints/HudComponents/HealthBar.h"
#include "Actors/Characters/PlayerCharacter.h"
#include "Animation/WidgetAnimation.h"
#include "Components/ProgressBar.h"


 void UHealthBar::InitWithHealthComp(UHealthComponent* InHealthComponent)
 {
 	if (!InHealthComponent) return;

 	HealthComp = InHealthComponent;

 	if (HealthComp)
 	{
 		// Delegate time baybee
 		HealthComp->OnHealthChange.AddDynamic(this, &UHealthBar::OnHealthChanged);
 		HealthComp->OnDamage.AddDynamic(this, &UHealthBar::OnDamageTaken);
 		HealthComp->OnHeal.AddDynamic(this, &UHealthBar::OnHealthGain);
 		
 		MaxPlayerHealth = HealthComp->GetMaxHealth();
 		HealthProgressBar->SetPercent(HealthComp->GetHealth() / MaxPlayerHealth);
 	}
 }

void UHealthBar::OnHealthChanged(const float NewHealth)
{
 	if (HealthProgressBar && HealthComp && MaxPlayerHealth != 0)
 	{
 		HealthProgressBar->SetPercent(NewHealth / MaxPlayerHealth);
 	}
}

 void UHealthBar::OnDamageTaken(const float DamageAmount)
 {
 	if (DamageAnimation)
 	{
 		PlayAnimation(DamageAnimation);
 	}
 }

// got rid of the sound call because the health bar shouldn't play a sound when the playerCharacter will already react to damage.
 void UHealthBar::OnHealthGain(const float HealthGained)
 {
 	if (HealAnimation)
 	{
 		PlayAnimation(HealAnimation);
 	}
 }

