// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NiagaraSystem.h"
#include "Hammer.generated.h"


UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UHammer : public USkeletalMeshComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHammer();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UNiagaraSystem* SwingVFXSystem;
	UPROPERTY(EditAnywhere, BlueprintReadWrite);
	UNiagaraComponent* SwingVFX;
	UPROPERTY(EditAnywhere, BlueprintReadWrite);
	UNiagaraComponent* RageSwingVFX;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UNiagaraSystem* RageVFXSystem;
	UPROPERTY(EditAnywhere, BlueprintReadWrite);
	UNiagaraComponent* RageVFX;
	UFUNCTION(BlueprintCallable)
	void OnPlayerRageUsed();
	UFUNCTION(BlueprintCallable)
	void OnPlayerRageEmptied();
};
