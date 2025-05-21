// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NiagaraSystem.h"
#include "Hammer.generated.h"


UCLASS(Blueprintable)
class AHammer : public AActor
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	AHammer();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite);
	UNiagaraComponent* RageVFX;
	UPROPERTY(EditAnywhere, BlueprintReadWrite);
	UStaticMeshComponent* Mesh;
	UFUNCTION(BlueprintCallable)
	void OnPlayerRageUsed();
	UFUNCTION(BlueprintCallable)
	void OnPlayerRageEmptied();
};
