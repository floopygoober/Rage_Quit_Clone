// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChange, float, NewHealth);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	// Sets default values for this component's properties
	UHealthComponent();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Health")
	float CurHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	bool OneSave;

	UFUNCTION()
	void HandleTakeDamage(AActor *DamagedActor, float Damage, const UDamageType *DamageType,
												AController *InstigatedBy, AActor *DamageCauser);

	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Health")
	void Heal(float HealAmount);

	UFUNCTION(BlueprintCallable, Category = "Health")
	void ResetHealth();

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetHealth() const { return CurHealth; }

	UFUNCTION(BlueprintPure, Category = "Health")
	bool IsDead() const { return CurHealth <= 0.0f; }

	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnDeath OnDeath;
	
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnHealthChange OnHealthChange;
};
