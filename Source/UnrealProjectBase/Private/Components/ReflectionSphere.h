// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "ReflectionSphere.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UNREALPROJECTBASE_API UReflectionSphere : public USphereComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UReflectionSphere();

	UFUNCTION(BlueprintCallable)
	void TryReflectActor(AActor* ReflectedActor);
};
