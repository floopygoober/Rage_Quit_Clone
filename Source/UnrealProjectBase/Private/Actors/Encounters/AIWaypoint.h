// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "AIWaypoint.generated.h"

class AEncounter;

UCLASS()
class UNREALPROJECTBASE_API AAIWaypoint : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AAIWaypoint();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSet<TObjectPtr<AAIWaypoint>> ConnectedWaypoints;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSet<TObjectPtr<ACharacter>> Occupants;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AEncounter* EncounterManagerRef;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bMakeAutomaticConnection = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USphereComponent> PlacementSphere;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USphereComponent> ConnectionSphere;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsAvailable = true;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void PostInitializeComponents() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	AAIWaypoint* GetBestWaypoint();
};
