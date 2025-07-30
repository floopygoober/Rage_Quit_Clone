// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WaypointGraph.generated.h"

class AAIWaypoint;

UCLASS(Placeable)
class UNREALPROJECTBASE_API AWaypointGraph : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AWaypointGraph();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waypoints")
	TSet<TObjectPtr<AAIWaypoint>> Waypoints;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Waypoints")
	float WaypointAutoConnectDistance = 2500.0f;
	
#if WITH_EDITORONLY_DATA
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Waypoints")
	TObjectPtr<UBillboardComponent> PlacementBillboard;
#endif

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION(BlueprintCallable)
	void InitWaypointGraph();

	UFUNCTION(BlueprintCallable)
	const AAIWaypoint* GetClosestValidWaypoint(FVector CheckPosition);

	UFUNCTION(BlueprintCallable)
	AAIWaypoint* GetBestWaypoint(AAIWaypoint* StartingWaypoint);
};
