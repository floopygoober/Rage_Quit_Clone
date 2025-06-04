// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Pickup.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class USphereComponent;
class URotatingMovementComponent;

UENUM(BlueprintType)
enum class EPickupTypes : uint8
{
	Health = 0 UMETA(DisplayName = "Health"),
	Rage = 1 UMETA(DisplayName = "Rage")
};

UCLASS()
class UNREALPROJECTBASE_API APickup : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APickup();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	USceneComponent* Root;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	UStaticMeshComponent* Mesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	USphereComponent* PickupRadius;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	URotatingMovementComponent* RotatingMovement;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector2D MinMaxLaunchForce;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	static void DropPickupsRandom(AActor* Dropper, int DropCount, TSubclassOf<APickup> Pickup, FVector SpawnLocation, float MinLaunchForce = 50.0f, float MaxLaunchForce = 150.0f);
};
