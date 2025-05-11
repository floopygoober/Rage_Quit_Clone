// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Environment/Interactable.h"
#include "GameFramework/Actor.h"
#include "Pushable.generated.h"

UCLASS(Blueprintable)
class APushable : public AInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APushable();

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = "Tunables")
	float SendForce = 30000.0f;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = "Tunables")
	float RageSendForce = 50000.0f;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Impacts")
	UDataAsset *ImpactData;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Impacts")
	UDataAsset *RageImpactData;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
