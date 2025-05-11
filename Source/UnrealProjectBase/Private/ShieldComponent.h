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
UCLASS(BlueprintType)
class UShieldComponent : public UStaticMeshComponent
{
	GENERATED_BODY()

public:
	UShieldComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ShieldRadius = 100;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UMaterialInstanceDynamic* ShieldMaterialInstance;

	UPROPERTY()
	UMaterialInstanceDynamic* ShieldMaterialDynamicInstance;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UHealthComponent* Health;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void UpdateShieldValue(float NewHealth);
};
