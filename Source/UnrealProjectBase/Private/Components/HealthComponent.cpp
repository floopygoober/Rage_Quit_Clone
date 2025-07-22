// Fill out your copyright notice in the Description page of Project Settings.

#include "HealthComponent.h"

#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	
	CurHealth = MaxHealth;

	if (AActor *Owner = GetOwner())
	{
		Owner->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::HandleTakeDamage);
	}
}


void UHealthComponent::SetHealth(float NewHealth)
{
	if (NewHealth > CurHealth)
	{
		Heal(NewHealth - CurHealth);
	}
	else if (NewHealth < CurHealth)
	{
		if (AActor* Owner = GetOwner())
		{
			HandleTakeDamage(Owner,
				CurHealth - NewHealth,
				nullptr,
				nullptr,
				nullptr);
		}
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("Set health to current health... silly billy!"));
	}
}

/**
 * 
 * @param DamagedActor 
 * @param Damage 
 * @param DamageType 
 * @param InstigatedBy 
 * @param DamageCauser 
 */
void UHealthComponent::HandleTakeDamage(AActor *DamagedActor, float Damage, const UDamageType *DamageType, AController *InstigatedBy, AActor *DamageCauser)
{
	if (IsDead() || Damage <= 0.0f) return;

	OnDamage.Broadcast(Damage);
	
	CurHealth = FMath::Clamp(CurHealth - Damage * (1.0f - DamageReductionRate), 0.0f, MaxHealth);

	if (Damage >= 999 && !bInvincible)
	{
		Kill();
		return;
	}

	if (bInvincible) CurHealth = FMath::Clamp(CurHealth, 1.0f, MaxHealth);
	
	if (OneSaveActive && CurHealth <= 1)
	{
		CurHealth = 1;
		OneSaveActive = false;
		OnReachOneSave.Broadcast();
	}

	OnHealthChange.Broadcast(CurHealth);

	if (IsDead())
	{
		OnDeath.Broadcast();
	}
}

// Called every frame
void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UHealthComponent::Heal(float HealAmount)
{
	if (IsDead() || HealAmount <= 0.0f) return;

	CurHealth = FMath::Clamp(CurHealth + HealAmount, 0.0f, MaxHealth);
	
	OnHeal.Broadcast(HealAmount);
	OnHealthChange.Broadcast(CurHealth);
}

void UHealthComponent::Kill()
{
	CurHealth = 0.0f;
	OnHealthChange.Broadcast(0.0f);
	OnDeath.Broadcast();
}

// also resets the onesave nature of the shield
void UHealthComponent::ResetHealth()
{
	Heal(MaxHealth);
	if (OneSave) OneSaveActive = true;
	OnHealthChange.Broadcast(CurHealth);
	OnHealthReset.Broadcast();
}
