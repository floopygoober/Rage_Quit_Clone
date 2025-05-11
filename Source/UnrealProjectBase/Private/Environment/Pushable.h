// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseChaosImpact.h"
#include "FMODAudioComponent.h"
#include "NiagaraComponent.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Interactable.h"
#include "Pushable.generated.h"

class UHealthComponent;

UCLASS()
class APushable : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
// Sets default values for this actor's properties
	APushable();
	
	virtual void Tick(float DeltaTime) override;

// components
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Mesh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UFMODAudioComponent> Swoosh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UNiagaraComponent> TravelTrail;

// properties
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tunables")
	float SendForce = 30000.0f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tunables")
	float RageSendForce = 50000.0f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tunables")
	TSubclassOf<ABaseChaosImpact> HitImpulse;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tunables")
	TSubclassOf<ABaseChaosImpact> RageHitImpulse;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tunables",
		meta=(ToolTip="Angle used to prevent pushables from exploding on collision with the floor. /n I don't advise changing this."))
	float MinDownAngleToHit = 10.0f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hookups",
		meta=(ToolTip="Sound played when the object ends its travel path and explodes. /n Seperate to the explosion sound. /n No rage version."))
	UFMODEvent* HitSound;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hookups")
	UNiagaraSystem* RageTravelTrail;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Hookups")
	UNiagaraSystem* RegularTravelTrail;
	
	
protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnHit(AActor* HitActor,
	AActor* OtherActor,
	FVector NormalImpulse,
	const FHitResult& Hit);

	UFUNCTION()
	void SendIt(AActor* Sender, const bool RageSend = false);

	UFUNCTION()
	virtual void OnMouseEnter_Implementation() override;
	UFUNCTION()
	virtual void OnMouseExit_Implementation() override;
	UFUNCTION()
	virtual void Interact_Implementation() override;

private:
	bool bIsRageSend = false;
	bool bIsTravelling = false;
	bool bIsSent = false;
};
