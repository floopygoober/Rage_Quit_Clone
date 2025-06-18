// Fill out your copyright notice in the Description page of Project Settings.


#include "Pickup.h"

#include "Components/SphereComponent.h"
#include "Controllers/CustomPlayerController.h"
#include "Data/FunctionLibraries/GameplayFunctions.h"
#include "GameFramework/RotatingMovementComponent.h"


// Sets default values
APickup::APickup()
{
	Root = CreateDefaultSubobject<USceneComponent>("Root");
	SetRootComponent(Root);

	PickupRadius = CreateDefaultSubobject<USphereComponent>("Pickup Radius");
	PickupRadius->SetupAttachment(Root);
	PickupRadius->SetCollisionProfileName(FName("Trigger"));
	PickupRadius->SetSphereRadius(150.0f);
	PickupRadius->CanCharacterStepUpOn = ECB_No;

	PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>("Pickup Mesh");
	PickupMesh->SetupAttachment(Root);

	RotatingMovement = CreateDefaultSubobject<URotatingMovementComponent>("Rotating Movement");
	RotatingMovement->UpdatedComponent = PickupMesh;
	RotatingMovement->RotationRate = FRotator(0.0f, 180.0f, 0.0f);
	RotatingMovement->bRotationInLocalSpace = false;
}

// Called when the game starts or when spawned
void APickup::BeginPlay()
{
	Super::BeginPlay();

	// setup collision responses in beginplay because the constructor doesn't like them?
	PickupMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	PickupMesh->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	// set collision response to player
	PickupMesh->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Overlap);
	// set object type to pickup
	PickupMesh->SetCollisionObjectType(ECollisionChannel::ECC_GameTraceChannel8);
	PickupMesh->CanCharacterStepUpOn = ECB_No;
	PickupMesh->OnComponentBeginOverlap.AddDynamic(this, &APickup::OnMeshBeginOverlap);
}

// Called every frame
void APickup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APickup::Pickup_Implementation(APlayerCharacter* PickerUpper)
{
	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, "Pickup function must be overwritten on: " + GetActorNameOrLabel());
}

void APickup::OnFirstOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                             UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	PickupMesh->SetSimulatePhysics(false);
	PickupMesh->RecreatePhysicsState();
}

void APickup::OnMeshBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bCanPickup)
	{
		if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(OtherActor))
		{
			Pickup(PlayerCharacter);

			if (ACustomPlayerController* PC = Cast<ACustomPlayerController>(PlayerCharacter->GetController()))
			{
				PC->PlayerCameraManager->StartCameraShake(PickupCameraShake);
			}
		}
	}
}

void APickup::DropPickupsRandom(AActor* Dropper,
                                int DropCount,
                                TSubclassOf<APickup> Pickup,
                                FVector SpawnLocation,
                                float MinLaunchForce,
                                float MaxLaunchForce)
{
	UWorld* World = Dropper->GetWorld();
	
	if (!World) return;
	
	// 
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParameters.TransformScaleMethod = ESpawnActorScaleMethod::OverrideRootScale;

	for (int i = 0; i < DropCount; i++)
	{
		APickup* NewPickup = World->SpawnActor<APickup>(
			Pickup,
			SpawnLocation,
			FRotator::ZeroRotator,
			SpawnParameters);
	
	
		if (UStaticMeshComponent* Mesh = NewPickup->GetComponentByClass<UStaticMeshComponent>())
		{
			Mesh->SetSimulatePhysics(true);
			Mesh->RecreatePhysicsState();
			
			FVector RandomConeVector = FMath::VRandCone(FVector::UpVector, 45.0f);
			float Force = FMath::RandRange(MinLaunchForce, MaxLaunchForce);
			
			Mesh->AddImpulse(RandomConeVector * Force,
				NAME_None,
				true);
	
			Mesh->OnComponentBeginOverlap.AddDynamic(NewPickup, &APickup::OnFirstOverlap);
		}
	}
}

void APickup::DropPickupsDistributedAroundPoint(AActor* Dropper, int DropCount, TSubclassOf<APickup> Pickup,
	FVector SpawnLocation, float DistributionRadius)
{
	UWorld* World = Dropper->GetWorld();
	if (!World) return;

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParameters.TransformScaleMethod = ESpawnActorScaleMethod::OverrideRootScale;

	TArray<FVector> SpawnPoints = UGameplayFunctions::GetPointsOnCircle(
		SpawnLocation,
		DistributionRadius,
		DropCount);
	
	for (int i = 0; i < DropCount; i++)
	{
		APickup* NewPickup = World->SpawnActor<APickup>(
			Pickup,
			SpawnPoints[i],
			FMath::VRand().Rotation(),
			SpawnParameters);
	}
}

