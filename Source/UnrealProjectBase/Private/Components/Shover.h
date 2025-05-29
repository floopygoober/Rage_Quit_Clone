// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Field/FieldSystemComponent.h"
#include "Shover.generated.h"

class UImpactData;
class UBoxComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UNREALPROJECTBASE_API UShover : public USceneComponent
{
	GENERATED_BODY()
	
public:
	// Sets default values for this component's properties
	UShover();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UImpactData> ImpactData;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable)
	void EnableShover();
};
