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

	
	float Radius = 80.0f;
	float ExplosionForce = 500.0f;
	float Damage = 1.0f;
	float ChaosDamage = 75000.0f;
	
public:
	ABaseChaosImpact();
	// Sets default values for this actor's properties
	ABaseChaosImpact(float NewRadius, float NewExplosionForce, float NewDamage, float NewChaosDamage);

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void StunInRadius(const TArray<TEnumAsByte<EObjectTypeQuery>>& CollisionProfilesToHit);
	void DamageInRadius(const TArray<TEnumAsByte<EObjectTypeQuery>>& CollisionProfilesToHit);
	void ChaosExplosion(const TArray<TEnumAsByte<EObjectTypeQuery>>& CollisionProfilesToHit);
	void CausePushInRadius(const TArray<TEnumAsByte<EObjectTypeQuery>>& CollisionProfilesToHit);


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
};
