// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Pickup.h"
#include "Orb.generated.h"

struct FTimeline;

UCLASS(NotPlaceable)
class UNREALPROJECTBASE_API AOrb : public APickup
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AOrb();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	static void DropOrbs(AActor* Dropper, TSubclassOf<AOrb> Orb, FVector SpawnLocation, UCurveFloat* DropCountByPlayerHP,
	                     float MinLaunchVel = 700.0f, float MaxLaunchVel = 1000.0f, float LaunchConeHalfAngleRad = 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TotalTravelTime = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RotationalVelocity = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LaunchLife = 1.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Deceleration = 4.0f;
	
private:
	float CurrentLerpRate = 0.0f;
	APlayerCharacter* Player = nullptr;
	FVector LaunchVector;
};
