// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

UENUM(BlueprintType)
enum class EHealthRegion : uint8
{
	HighHealth UMETA(DisplayName = "High Health"),
	LowHealth UMETA(DisplayName = "Low Health")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FHealthEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChange, float, NewHealth);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	// Sets default values for this component's properties
	UHealthComponent();

	UPROPERTY(BlueprintReadOnly, Category = "Health")
	float CurHealth;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Health")
	bool bInvincible = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth = 100;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float LowHealthBarrier = 30.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health", meta=(ClampMin = "0.0", ClampMax = "1.0"))
	float DamageReductionRate = 0.0f;

	// Called when the game starts
	virtual void BeginPlay() override;

	bool OneSave;
	bool OneSaveActive;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Health")
	void Heal(float HealAmount);

	UFUNCTION(BlueprintCallable, Category = "Health")
	void Kill();

	UFUNCTION(BlueprintCallable, Category = "Health")
	void ResetHealth();

#pragma region SETTERS_GETTERS
public:
	UFUNCTION(BlueprintPure, Category = "Health")
	float GetHealth() const { return CurHealth; }

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetMaxHealth() const { return MaxHealth; }

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetDamageReductionRate() const { return DamageReductionRate; }
	
	UFUNCTION(BlueprintCallable, Category = "Health")
	float GetLowHealthBarrier() const { return LowHealthBarrier; }

	UFUNCTION(BlueprintCallable, Category = "Health")
	void SetDamageReductionRate(const float Value) { DamageReductionRate = Value; }

	UFUNCTION(BlueprintCallable, Category = "Health")
	void SetHealth(float NewHealth);
#pragma endregion
	
	UFUNCTION(BlueprintPure, Category = "Health")
	bool IsDead() const { return CurHealth <= 0.0f; }

	UFUNCTION(BlueprintCallable, Category = "Health")
	void HandleTakeDamage(AActor *DamagedActor, float Damage, const UDamageType *DamageType,
												AController *InstigatedBy, AActor *DamageCauser);

	UPROPERTY(BlueprintAssignable, Category = "Health")
	FHealthEvent OnDeath;
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FHealthEvent OnReachOneSave;
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FHealthEvent OnHealthReset;
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnHealthChange OnHealthChange;
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnHealthChange OnHeal;
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnHealthChange OnDamage;

	UFUNCTION()
	void SetOneSave(bool NewOneSaveValue)
	{
		OneSave = NewOneSaveValue;
		OneSaveActive = OneSave;
	}
};
