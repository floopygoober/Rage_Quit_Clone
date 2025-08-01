// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FMODBlueprintStatics.h"
#include "Components/SphereComponent.h"
#include "ReflectionSphere.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSuccessfulReflect, FVector, ReflectLocation);

class UFMODEvent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UNREALPROJECTBASE_API UReflectionSphere : public USphereComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UReflectionSphere();
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Parry")
	FVector ParryTargetOffset = FVector(0.0f, 0.0f, 60.0f);

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Parry")
	TObjectPtr<UFMODEvent> SuccessfulParrySFX; 
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Parry")
	TObjectPtr<UFMODEvent> StartParrySFX; 
	
	UPROPERTY(BlueprintAssignable, Category = "Parry")
	FOnSuccessfulReflect OnSuccessfulReflect;

	UFUNCTION(BlueprintCallable, Category = "Parry")
	void EnableParry()
	{
		SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		UFMODBlueprintStatics::PlayEvent2D(GetWorld(), StartParrySFX, true);
	}
	
	UFUNCTION(BlueprintCallable, Category = "Parry")
	void DisableParry()
	{
		SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	UFUNCTION(BlueprintCallable)
	void TryReflectActor(AActor* ReflectedActor);
};
