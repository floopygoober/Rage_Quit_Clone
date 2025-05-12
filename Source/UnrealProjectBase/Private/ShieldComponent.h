// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "HealthComponent.h"
#include "ShieldComponent.generated.h"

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
	float LaunchPlayerForce = 30000.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UHealthComponent* Health;

	UFUNCTION(BlueprintCallable)
	void SetShield(const bool bIsShieldUp);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void UpdateShieldValue(float NewHealth);
};
