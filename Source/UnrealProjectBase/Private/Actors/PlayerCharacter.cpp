// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"

#include "FrameTypes.h"
#include "GameplayTagAssetInterface.h"
#include "Components/CapsuleComponent.h"
#include "Interfaces/TargettableForDashSmash.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
APlayerCharacter::APlayerCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

#pragma region Callbacks
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	DashSmashTargetingCapsule = Cast<UCapsuleComponent>(GetDefaultSubobjectByName(FName("DashSmashTargetingCapsule")));
	if (!DashSmashTargetingCapsule) UE_LOG(LogTemp, Warning, TEXT("Didn't find dash smash targeting capsule on player"));

	DashSmashTargetingCapsule->OnComponentBeginOverlap.AddDynamic(this, &APlayerCharacter::OnOverlapBegin);
	DashSmashTargetingCapsule->OnComponentEndOverlap.AddDynamic(this, &APlayerCharacter::OnOverlapEnd);
}

void APlayerCharacter::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	CurrentTargetableActors.Add(OtherActor);
}

void APlayerCharacter::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	CurrentTargetableActors.Remove(OtherActor);
}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

#pragma endregion

/**
 * WILL RETURN NULLPTR IF NO VALID ACTOR IS FOUND
 * @return 
 */
AActor* APlayerCharacter::GetCurrentDashSmashTarget()
{
	TObjectPtr<AActor> TargetActor = nullptr;
	float CurrentTargetDistanceSqr = 0.0f;
	
	for (TObjectPtr<AActor> PotentialTargetableActor : CurrentTargetableActors)
	{
		if (PotentialTargetableActor->GetClass()->ImplementsInterface(UTargettableForDashSmash::StaticClass()))
		{
			if (!TargetActor)
			{
				TargetActor = PotentialTargetableActor;
				CurrentTargetDistanceSqr = FVector::DistSquared(TargetActor->GetActorLocation(), GetActorLocation());
			}
			else if (FVector::DistSquared(TargetActor->GetActorLocation(), GetActorLocation()) < CurrentTargetDistanceSqr)
			{
				TargetActor = PotentialTargetableActor;
				CurrentTargetDistanceSqr = FVector::DistSquared(TargetActor->GetActorLocation(), GetActorLocation());
			}
		}
	}

	return TargetActor;
}

void APlayerCharacter::DoDashSmash(FVector TargetedActorLocation)
{
	FVector2D FlatTargetActorToPlayerVector2D(TargetedActorLocation - GetActorLocation());
	DashSmashStartPoint = GetActorLocation();
	DashSmashEndPoint = TargetedActorLocation + FlatTargetActorToPlayerVector2D.Normalize() * PlayerStats->DashSmashShortenDist;

	DashDuration = (DashSmashStartPoint - DashSmashEndPoint).Length() / PlayerStats->DashSmashSpeed;
	DashTimeRemaining = DashDuration;
	
	GetWorldTimerManager().SetTimer(DashTimerHandle, this, &APlayerCharacter::DashSmashLerpToLocation, 0.01f, true);
}

void APlayerCharacter::DashSmashLerpToLocation()
{
	if (DashTimeRemaining <= 0) GetWorldTimerManager().ClearTimer(DashTimerHandle);
	else
	{
		DashTimeRemaining -= GetWorld()->DeltaTimeSeconds;
		SetActorLocation(UKismetMathLibrary::VLerp(DashSmashStartPoint, DashSmashEndPoint, (DashDuration - DashTimeRemaining) / DashDuration));
	}

}
