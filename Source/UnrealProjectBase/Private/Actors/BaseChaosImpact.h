// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/ImpactData.h"
#include "GameFramework/Actor.h"
#include "Field/FieldSystemObjects.h"
#include "Field/FieldSystemComponent.h"
#include "BaseChaosImpact.generated.h"

UCLASS()
class ABaseChaosImpact : public AActor
{
	GENERATED_BODY()

private:
	// general field components
	UPROPERTY(VisibleAnywhere)
	UFieldSystemMetaDataFilter* FieldSystemMetaDataFilter;
	
	UPROPERTY(VisibleAnywhere)
	UFieldSystemComponent* FieldSystemComponent;

	UPROPERTY(VisibleAnywhere)
	UCullingField* CullingField;
	
	// radial field components
	UPROPERTY(VisibleAnywhere)
	URadialVector* RadialVector;
	
	UPROPERTY(VisibleAnywhere)
	URadialFalloff* RadialFalloff;

	// box field components
	UPROPERTY(VisibleAnywhere)
	UBoxFalloff* BoxFalloff;

	UPROPERTY(VisibleAnywhere)
	UUniformVector* UniformVector;

	UPROPERTY(VisibleAnywhere)
	TArray<TEnumAsByte<EObjectTypeQuery>> CollisionProfilesToHit = {
		UEngineTypes::ConvertToObjectType(ECC_WorldDynamic),
		UEngineTypes::ConvertToObjectType(ECC_PhysicsBody),
		UEngineTypes::ConvertToObjectType(ECC_Pawn),
		// "Enemy" custom collision channel
		UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel4),
		// "Coworker" custom collision channel
		UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel7),
		UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel5),
		UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel6),
		UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel8),
	};

	UFUNCTION()
	void ImpactGetOverlappingActors();

	float ScalingFactor = 1.0f;
	
public:
	ABaseChaosImpact();
	
	// Sets default values for this actor's properties
	UFUNCTION(BlueprintCallable)
	void Initialize(UImpactData* ImpactParams, float NewScalingFactor = 1.0f);

	UFUNCTION(BlueprintCallable)
	void DoAllActions();
	UFUNCTION(BlueprintCallable)
	void DoAllActionsWithDelay(float Delay = 0.0f);
	UFUNCTION()
	void StunInRadius();
	UFUNCTION()
	void DamageInRadius();
	UFUNCTION()
	void ChaosExplosion();
	UFUNCTION()
	void ChaosExplosionEffects() const;
	UFUNCTION()
	void CausePushInRadius();
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	TArray<AActor*> OverlappedActors;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UImpactData* ImpactData;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
};
