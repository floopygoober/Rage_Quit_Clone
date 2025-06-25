// Fill out your copyright notice in the Description page of Project Settings.


#include "SubSystems/MyGameInstanceSubsystem.h"

// fire off the delegate for the hud to react to. 
void UMyGameInstanceSubsystem::NotifyEnemyDeath(AActor* DeadEnemy)
{
	OnEnemyDeath.Broadcast(DeadEnemy);
}
