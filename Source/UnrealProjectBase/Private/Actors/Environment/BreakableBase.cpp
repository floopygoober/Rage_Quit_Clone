// Fill out your copyright notice in the Description page of Project Settings.


#include "BreakableBase.h"

#include "FMODBlueprintStatics.h"
#include "NavModifierComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Actors/Characters/PlayerCharacter.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
ABreakableBase::ABreakableBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// set up mesh?
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	Mesh->SetupAttachment(GC);
	Mesh->BodyInstance.bLockRotation = true;
	Mesh->BodyInstance.bLockTranslation = true;
	if (RestCollection->RootProxyData.ProxyMeshes[0])
	{
		Mesh->SetStaticMesh(RestCollection->RootProxyData.ProxyMeshes[0]);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf( TEXT("No proxy mesh set in: %s"), *GetName()));
	}

	// set up navmodifier
	NavModifier = CreateDefaultSubobject<UNavModifierComponent>(TEXT("NavModifierComponent"));
	NavModifier->NavMeshResolution = ENavigationDataResolution::High;
	NavModifier->SetComponentTickEnabled(false);
}

// Called when the game starts or when spawned
void ABreakableBase::BeginPlay()
{
	Super::BeginPlay();
}

void ABreakableBase::OnFirstBreak()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("OnFirstBreak default implementation must be overriden in blueprint"));
}

// Called every frame
void ABreakableBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABreakableBase::ReplaceGC_Implementation()
{
	if (HasBroken) return;
	HasBroken = true;
		
	Mesh->DestroyComponent();
	
	// create and set up GC component
	GC = NewObject<UGeometryCollectionComponent>(this);
	SetRootComponent(GC);
	GC->RegisterComponent();
	GC->SetRelativeLocation(FVector::ZeroVector);
	GC->SetRelativeRotation(FRotator::ZeroRotator);
	GC->bApplyImpulseOnDamage = false;
	GC->bReplicatePhysicsToAutonomousProxy = false;
	GC->SetNotifyRigidBodyCollision(true);
	GC->SetGenerateOverlapEvents(true);
	GC->SetCollisionProfileName(TEXT("BlockAllDynamic"), true);
	// GC specific things
	GC->SetOneWayInteractionLevel(1);
	GC->SetDamageThreshold({50000.0f, 50000.0f});
	GC->bNotifyBreaks = true;
	GC->bNotifyCollisions = true;
	GC->bAllowRemovalOnBreak = false;
	GC->SetDamagePropagationData(FGeometryCollectionDamagePropagationData(true, 0.0f, 0.0f));
	GC->SetEnableDamageFromCollision(false);
	GC->bAllowRemovalOnBreak = true;
	GC->OnChaosBreakEvent.AddUniqueDynamic(this, &ABreakableBase::OnChaosBreakEvent);
}


void ABreakableBase::OnChaosBreakEvent(const FChaosBreakEvent& BreakEvent)
{
	if (GC)
	{
		if (UWorld* World = GetWorld())
		{
			GC->CrumbleCluster(BreakEvent.Index);
			UFMODBlueprintStatics::PlayEventAtLocation(
				World,
				BreakSound,
				FTransform(BreakEvent.Location),
				true
				);

			UNiagaraFunctionLibrary::SpawnSystemAtLocation(
				World,
				BreakVFX,
				BreakEvent.Location);

			if (APlayerCharacter* PC = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerPawn(World, 0)))
			{
				PC->AddRage(RageToAdd);
			}

			OnFirstBreak();
		}
	}
}

