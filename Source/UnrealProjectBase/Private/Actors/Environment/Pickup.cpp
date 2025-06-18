// Fill out your copyright notice in the Description page of Project Settings.


#include "Pickup.h"

#include "Components/SphereComponent.h"
#include "Controllers/CustomPlayerController.h"
#include "Data/FunctionLibraries/GameplayFunctions.h"


// Sets default values
APickup::APickup()
{
	PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>("Pickup Mesh");
	SetRootComponent(PickupMesh);

	PickupRadius = CreateDefaultSubobject<USphereComponent>("Pickup Radius");
	PickupRadius->SetupAttachment(PickupMesh);
	PickupRadius->SetCollisionProfileName(FName("Trigger"));
	PickupRadius->SetSphereRadius(150.0f);
	PickupRadius->CanCharacterStepUpOn = ECB_No;

	RotatingMovement = CreateDefaultSubobject<URotatingMovementComponent>("Rotating Movement");
	RotatingMovement->UpdatedComponent = PickupMesh;
	RotatingMovement->RotationRate = FRotator(0.0f, 180.0f, 0.0f);
	RotatingMovement->bRotationInLocalSpace = false;
}

// Called when the game starts or when spawned
void APickup::BeginPlay()
{
	Super::BeginPlay();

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

