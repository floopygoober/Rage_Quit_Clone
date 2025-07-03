// Fill out your copyright notice in the Description page of Project Settings.


#include "Shover.h"

#include "Actors/BaseChaosImpact.h"
#include "Kismet/GameplayStatics.h"


// Sets default values for this component's properties
UShover::UShover()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UShover::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if (UWorld* World = GetWorld())
	{
		GetOwner()->GetWorldTimerManager().ClearTimer(ShoverTimerHandle);
	}
}

// Called when the game starts
void UShover::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

// Called every frame
void UShover::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UShover::StartShover()
{
	if (AActor* Owner = GetOwner())
	{
		FTimerManagerTimerParameters TimerParameters(true, true, 0.0f);

		TrackedHitActors.Add(Owner);
		
		TWeakObjectPtr WeakThis = this;
		Owner->GetWorldTimerManager().SetTimer(
			ShoverTimerHandle,
			FTimerDelegate::CreateLambda([WeakThis](){
				if (!WeakThis.IsValid() || !WeakThis->GetOwner()) return;
				WeakThis->DoShover();
			}),
			0.05f,
			TimerParameters);
	}
}

void UShover::DoShover()
{
	TArray<AActor*> HitActors;
	bool DidHit = UKismetSystemLibrary::SphereOverlapActors(
		GetWorld(),
		GetComponentLocation(),
		ImpactData->Radius + DetectionRadiusAdjustment,
		ABaseChaosImpact::GetObjectTypesToHit(),
		nullptr,
		{},
		HitActors);
	
	if (DidHit)
	{
		for (int i = 0; i < HitActors.Num(); ++i)
		{
			if (!TrackedHitActors.Contains(HitActors[i]))
			{
				TrackedHitActors.Add(HitActors[i]);
				OnShoverFirstHit.Broadcast();
			}
		}
		
		FActorSpawnParameters SpawnParameters;
		SpawnParameters.Instigator = Cast<APawn>(GetOwner());
		
		TObjectPtr<ABaseChaosImpact> NewChaosImpact = GetWorld()->SpawnActor<ABaseChaosImpact>(
			ABaseChaosImpact::StaticClass(),
			GetComponentLocation(),
			GetComponentRotation(),
			SpawnParameters);

		NewChaosImpact->Initialize(ImpactData, {});
		NewChaosImpact->DoAllActions();
	}
}

void UShover::EndShover()
{
	if (AActor* Owner = GetOwner()) Owner->GetWorldTimerManager().ClearTimer(ShoverTimerHandle);
	TrackedHitActors.Empty();
}


