// Fill out your copyright notice in the Description page of Project Settings.


#include "Pickup.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
APickup::APickup()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void APickup::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void APickup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APickup::OnFirstOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (UStaticMeshComponent* Mesh = GetComponentByClass<UStaticMeshComponent>())
	{
		Mesh->SetSimulatePhysics(true);
		Mesh->RecreatePhysicsState();
	}
}

void APickup::DropPickupsRandom(AActor* Dropper,
                                int DropCount,
                                TSubclassOf<APickup> Pickup,
                                FVector SpawnLocation,
                                float MinLaunchForce,
                                float MaxLaunchForce)
{
	// UWorld* World = Dropper->GetWorld();
	//
	// if (!World) return;
	//
	// FActorSpawnParameters SpawnParameters;
	// SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	// SpawnParameters.TransformScaleMethod = ESpawnActorScaleMethod::OverrideRootScale;
	//
	// for (int i = 0; i < DropCount; i++)
	// {
	// 	APickup* NewPickup = World->SpawnActor<APickup>(
	// 		Pickup,
	// 		SpawnLocation,
	// 		FRotator::ZeroRotator,
	// 		SpawnParameters);
	//
	// 	FVector RandomizedVector = UKismetMathLibrary::RandomUnitVectorInConeInDegrees( FVector::UpVector, 80.0f);
	//
	// 	if (UStaticMeshComponent* Mesh = NewPickup->GetComponentByClass<UStaticMeshComponent>())
	// 	{
	// 		Mesh->IgnoreActorWhenMoving(Dropper, true);
	// 		Mesh->SetSimulatePhysics(true);
	// 		
	// 		if (UPrimitiveComponent* DropperMesh = Dropper->GetComponentByClass<UPrimitiveComponent>())
	// 		{
	// 			DropperMesh->IgnoreActorWhenMoving(NewPickup, true);
	// 		}
	// 		
	// 		Mesh->RecreatePhysicsState();
	//
	// 		Mesh->AddImpulse(RandomizedVector * UKismetMathLibrary::RandomFloatInRange(MinLaunchForce, MaxLaunchForce),
	// 			NAME_None,
	// 			true);
	//
	// 		Mesh->OnComponentBeginOverlap.AddDynamic(NewPickup, &APickup::OnFirstOverlap);
	// 	}
	// }
}
