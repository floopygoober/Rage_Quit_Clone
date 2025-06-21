// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "HealthComponent.h"
#include "ShieldComponent.generated.h"

class UNiagaraSystem;
class UFMODEvent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnShieldEvent);

/**
 * 
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UShieldComponent : public UStaticMeshComponent
{
	GENERATED_BODY()

public:
	UShieldComponent();
	
	UPROPERTY()
	UMaterialInstanceDynamic* ShieldMaterialDynamicInstance;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	float LaunchPlayerForce = 600.0f;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	float LaunchPlayerAngle = 30.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	UFMODEvent* ShieldBreakSound;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	UFMODEvent* ShieldDownSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	UFMODEvent* ShieldResetSound;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	UNiagaraSystem* ShieldBreakVFX;

	// Not currently implemented!
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	UNiagaraSystem* ShieldResetVFX;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	TSubclassOf<UCameraShakeBase> ShieldBreakCameraShake;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UHealthComponent* Health;

	UPROPERTY(BlueprintAssignable)
	FOnShieldEvent OnShieldBreak;
	UPROPERTY(BlueprintAssignable)
	FOnShieldEvent OnShieldReset;
	
	UFUNCTION(BlueprintCallable)
	void SetShieldActive(const bool bIsShieldUp);

	UFUNCTION()
	void ClearShield();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void UpdateShieldValue(float NewHealth);

	UFUNCTION()
	void LaunchPlayer(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};
