// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HealthComponent.h"
#include "AntennaBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRespawnFromAntenna);

UCLASS()

class AAntennaBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAntennaBase();
	// Called every frame
	virtual void Tick(float DeltaTime) override;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// create a delegate to send off notifications to any subscribers
	// if you're dead, rise again. literally undead urself.
	virtual void RespawnInRadius();
	
	// add a health component so this can be damaged.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	UHealthComponent* HealthComponent;
	
private:

	//Wakey wakey. (broadcast so dead bots come back to life)
	UPROPERTY(BlueprintAssignable, Category = "Respawn")
	FRespawnFromAntenna OnRespawnNotification;

	

};
