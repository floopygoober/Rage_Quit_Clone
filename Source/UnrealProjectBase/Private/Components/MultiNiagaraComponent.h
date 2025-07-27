// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NiagaraComponent.h"
#include "MultiNiagaraComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UNREALPROJECTBASE_API UMultiNiagaraComponent : public UNiagaraComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UMultiNiagaraComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Niagara")
	TArray<TObjectPtr<UNiagaraSystem>> Systems = {};

	UFUNCTION(BlueprintCallable, Category = "Niagara")
	void ActivateWithSystem(int SystemIndex);
};
