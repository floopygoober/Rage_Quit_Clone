// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Field/FieldSystemObjects.h"
#include "Field/FieldSystemComponent.h"
#include "BaseChaosImpact.generated.h"

UCLASS()
class ABaseChaosImpact : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABaseChaosImpact();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void StunInRadius();
	void DamageInRadius();
	void ChaosExplosion();
	void CausePushInRadius();

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class URadialVector> RadialVector;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class UCullingField> CullingField;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class URadialFalloff> RadialFalloff;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class UFieldSystemComponent> FieldSystemComponent;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class UFMODAudioComponent> FmodAudioComponent;
};
