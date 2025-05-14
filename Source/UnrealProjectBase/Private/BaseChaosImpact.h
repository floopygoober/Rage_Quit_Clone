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
		UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_WorldDynamic),
		UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_PhysicsBody),
		UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn),
	};

	UPROPERTY(EditDefaultsOnly)
	const UImpactData* ImpactData;

	UFUNCTION()
	TArray<AActor*> ImpactGetOverlappingActors() const;
	
	
public:
	ABaseChaosImpact();
	
	// Sets default values for this actor's properties
	UFUNCTION(BlueprintCallable)
	void Initialize(const UImpactData* ImpactParams);

	UFUNCTION(BlueprintCallable)
	void DoAllActions();
	UFUNCTION(BlueprintCallable)
	void StunInRadius();
	UFUNCTION(BlueprintCallable)
	void DamageInRadius();
	UFUNCTION(BlueprintCallable)
	void ChaosExplosion();
	UFUNCTION()
	void ChaosExplosionEffects();
	UFUNCTION(BlueprintCallable)
	void CausePushInRadius();
	UFUNCTION(BlueprintCallable)
	void CauseUniqueHitInRadius();
	// Called every frame
	virtual void Tick(float DeltaTime) override;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
};
