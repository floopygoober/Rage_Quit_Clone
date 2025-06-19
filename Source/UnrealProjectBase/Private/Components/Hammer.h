// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NiagaraSystem.h"
#include "Animation/SkeletalMeshActor.h"
#include "Hammer.generated.h"


UCLASS()
class AHammer : public ASkeletalMeshActor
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
	virtual void Tick(float Delta) override;

#pragma region CCOMPONENTS
	UPROPERTY(EditAnywhere, BlueprintReadWrite);
	UNiagaraComponent* SwingVFXComponent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite);
	UNiagaraComponent* RageVFXComponent;

#pragma endregion

#pragma region UPROPERTIES
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UNiagaraSystem* SwingVFXSystem;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UNiagaraSystem* RageVFXSystem;

#pragma endregion
	
	UFUNCTION(BlueprintCallable)
	void OnPlayerRageUsed();
	UFUNCTION(BlueprintCallable)
	void OnPlayerRageEmptied();
};
