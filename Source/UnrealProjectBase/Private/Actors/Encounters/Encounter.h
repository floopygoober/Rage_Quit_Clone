// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Encounter.generated.h"

class AAIWaypoint;

UCLASS()
class UNREALPROJECTBASE_API AEncounter : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEncounter();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Waypoints")
	TSet<TObjectPtr<AAIWaypoint>> Waypoints;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Waypoints")
	float WaypointAutoConnectDistance = 2500.0f;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frames
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	void InitializeWaypoints();

	UFUNCTION(BlueprintCallable)
	AAIWaypoint* GetClosestValidWaypoint(FVector CheckPosition);
};
