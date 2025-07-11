// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Hammer.h"

#include "NiagaraComponent.h"
#include "Actors/Characters/PlayerCharacter.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
AHammer::AHammer()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryActorTick.bCanEverTick = true;

	// setup components
	SwingVFXComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("SwingVFX"));
	SwingVFXComponent->SetupAttachment(RootComponent);
	SwingVFXComponent->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	SwingVFXComponent->SetAutoActivate(false);

	RageVFXComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("RageVFX"));
	RageVFXComponent->SetupAttachment(RootComponent);
	RageVFXComponent->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	RageVFXComponent->SetAutoActivate(false);

	GetSkeletalMeshComponent()->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
}


// Called when the game starts
void AHammer::BeginPlay()
{
	Super::BeginPlay();

	// get ref to player
	if (GetWorld())
	{
		if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)))
		{
			// PlayerCharacter->OnRageUsed.AddDynamic(this, &AHammer::OnPlayerRageUsed);
			// PlayerCharacter->OnRageEmptied.AddDynamic(this, &AHammer::OnPlayerRageEmptied);
		}
	}
	else
	{
		// UE_LOG(LogTemp, Error, TEXT("HammerHead socket does not exist on bpc_hammer skeletal mesh"));
	}
}

void AHammer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AHammer::OnPlayerRageUsed()
{
	RageVFXComponent->Activate(true);
}

void AHammer::OnPlayerRageEmptied()
{
	RageVFXComponent->Deactivate();
}

