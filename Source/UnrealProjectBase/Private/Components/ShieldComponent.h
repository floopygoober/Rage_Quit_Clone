// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FMODBlueprintStatics.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "HealthComponent.h"
#include "NiagaraComponent.h"
#include "ShieldComponent.generated.h"

class UNiagaraSystem;
class UFMODEvent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FShieldEvent);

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
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	float ShieldDownTime = 3.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	UFMODEvent* ShieldDamageSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	UFMODEvent* ShieldBreakSound;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	UFMODEvent* ShieldDownSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	UFMODEvent* ShieldResetSound;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	UNiagaraSystem* ShieldDamageVFX;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	UNiagaraSystem* ShieldBreakVFX;

	// UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	// UNiagaraSystem* ShieldDownVFX;

	// UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	// UNiagaraComponent* ShieldDownVFXComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	UNiagaraSystem* ShieldResetVFX;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Plugs")
	TSubclassOf<UCameraShakeBase> ShieldBreakCameraShake;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UHealthComponent* Health;

	UPROPERTY(BlueprintAssignable)
	FShieldEvent OnShieldDamage;

	UPROPERTY(BlueprintAssignable)
	FShieldEvent OnShieldBreak;
	
	UPROPERTY(BlueprintAssignable)
	FShieldEvent OnShieldReset;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void UpdateShieldValue(float NewHealth);

	UFUNCTION()
	void BreakShield();

	UFUNCTION()
	void ResetShield();

	UFUNCTION()
	void ClearShield();
	
	UFUNCTION()
	void LaunchPlayer(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	TWeakObjectPtr<UFMODAudioComponent> ShieldDownFMODComponent;
	FTimerHandle ShieldBreakTimerHandle;
};