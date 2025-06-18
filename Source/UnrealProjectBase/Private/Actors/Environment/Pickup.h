// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Pickup.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class USphereComponent;
class URotatingMovementComponent;

UCLASS()
class UNREALPROJECTBASE_API APickup : public AActor
{
	GENERATED_BODY()

public:
#pragma region COMPONENTS

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USceneComponent* Root;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* PickupMesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USphereComponent* PickupRadius;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	URotatingMovementComponent* RotatingMovement;
	
#pragma endregion
	
	// Sets default values for this actor's properties
	APickup();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector2D MinMaxLaunchForce;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UCameraShakeBase> CameraShake;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void OnFirstOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION(BlueprintCallable)
	void OnMeshCollision(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION(BlueprintCallable)
	static void DropPickupsRandom(AActor* Dropper, int DropCount, TSubclassOf<APickup> Pickup, FVector SpawnLocation, float MinLaunchForce = 50.0f, float MaxLaunchForce = 150.0f);
	
	UFUNCTION(BlueprintCallable)
	static void DropPickupsDistributedAroundPoint(AActor* Dropper, int DropCount, TSubclassOf<APickup> Pickup, FVector SpawnLocation, float DistributionRadius);
};
