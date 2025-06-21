// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Field/FieldSystemComponent.h"
#include "Shover.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnShoverFirstHit);

class UImpactData;
class UBoxComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UNREALPROJECTBASE_API UShover : public USceneComponent
{
	GENERATED_BODY()
	
public:
	// Sets default values for this component's properties
	UShover();
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UImpactData> ImpactData;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DetectionRadiusAdjustment;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable)
	void StartShover();
	UFUNCTION()
	void DoShover();
	UFUNCTION(BlueprintCallable)
	void EndShover();
	
	UPROPERTY(BlueprintAssignable)
	FOnShoverFirstHit OnShoverFirstHit;

private:
	TArray<AActor*> TrackedHitActors;
	FTimerHandle ShoverTimerHandle;
};
