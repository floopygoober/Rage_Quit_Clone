 // Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetBlueprints/Healthbar.h"
#include "Components/ProgressBar.h"

void UHealthbar::SetHealth(float CurrentHealth, float MaxHealth)
{
 // check if there is a health bar. it'll crash if there isn't one. 
  if(HealthBar)
  {
    HealthBar->SetPercent(CurrentHealth / MaxHealth);		
  }
}