// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/BaseChaosImpact.h"
#include "FMODAudioComponent.h"
#include "NiagaraComponent.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Actor.h"
#include "Interfaces/TargettableForDashSmash.h"
#include "Pushable.generated.h"

class UHealthComponent;

UCLASS()
class APushable : public AActor, public ITargettableForDashSmash
{
	GENERATED_BODY()
	
public:	
// Sets default values for this actor's properties
	APushable();
	
	virtual void Tick(float DeltaTime) override;

// components
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* Mesh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
	UFMODAudioComponent* Swoosh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
	UNiagaraComponent* TravelTrail;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
	UTimelineComponent* TravelTimeline;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
	USceneComponent* ExplosionSpawnPoint;

// properties
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tunables")
	UImpactData* HitImpactParams;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tunables",
		meta=(ToolTip="Angle used to prevent pushables from exploding on collision with the floor. /n I don't advise changing this."))
	float MinDownAngleToHit = 10.0f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tunables")
	int PushableHealth = 1;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hookups",
		meta=(ToolTip="Sound played when the object ends its travel path and explodes. /n Seperate to the explosion sound. /n No rage version."))
	UFMODEvent* HitSound;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hookups")
	UNiagaraSystem* RageTravelTrail;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hookups")
	UNiagaraSystem* RegularTravelTrail;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DONT TOUCH FOR NOW")
	UClass* ImpactClass;
	
	UFUNCTION(BlueprintCallable)
	void SendIt(AActor* Sender, float Distance, float Duration, UImpactData* HitImpactData, bool RageSend);

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnHit(AActor* HitActor,
	AActor* OtherActor,
	FVector NormalImpulse,
	const FHitResult& Hit);
	
	UFUNCTION()
	void OnTimelineFinished();
	
	UFUNCTION()
	void OnTimelineFloat(float CurveValue);

	UFUNCTION()
	void Explode();

private:
	bool bIsRageSend = false;
	bool bIsSent = false;
	FVector Deceleration;
	FVector VelocityAtLaunch = FVector::Zero();
	FVector StartPos;
	FVector MovementVector;
	TArray<AActor*> ActorsToAvoid;

	UPROPERTY()
	UCurveFloat* RuntimeCurve;
};
