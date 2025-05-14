// Fill out your copyright notice in the Description page of Project Settings.

#include "HealthComponent.h"

#include "Kismet/KismetMathLibrary.h"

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

void UHealthComponent::HandleTakeDamage(AActor *DamagedActor, float Damage, const UDamageType *DamageType, AController *InstigatedBy, AActor *DamageCauser)
{
	if (IsDead() || Damage <= 0.0f) return;
	
	if (Damage >= 10.0f && !IsDead())
	{
		OnHealthChange.Broadcast(0);
		OnDeath.Broadcast();
		return;
	}

	CurHealth = FMath::Clamp(CurHealth - Damage, 0.0f, MaxHealth);

	if (OneSaveActive && UKismetMathLibrary::NearlyEqual_FloatFloat(CurHealth, 0.0f))
	{
		CurHealth = 1;
		OneSaveActive = false;
		FOnShieldBreak.Broadcast();
	}

	// GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, "Health decreased");
	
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
}

void UHealthComponent::ResetHealth()
{
	CurHealth = MaxHealth;
	if (OneSave) OneSaveActive = true;
}
