// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Hammer.h"

#include "NiagaraComponent.h"
#include "Actors/PlayerCharacter.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UHammer::UHammer()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// create components
	FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;

	RageVFX = CreateDefaultSubobject<UNiagaraComponent>(TEXT("RageVFX"));
	RageVFX->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	
	SwingVFX = CreateDefaultSubobject<UNiagaraComponent>(TEXT("SwingVFX"));
	SwingVFX->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
}


// Called when the game starts
void UHammer::BeginPlay()
{
	Super::BeginPlay();

	// get ref to player
	if (GetWorld())
	{
		if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)))
		{
			PlayerCharacter->OnRageUsed.AddDynamic(this, &UHammer::OnPlayerRageUsed);
			PlayerCharacter->OnRageEmptied.AddDynamic(this, &UHammer::OnPlayerRageEmptied);
		}
	}
	
	RageVFX->SetupAttachment(this, FName("HammerHead"));
	SwingVFX->SetupAttachment(this, FName("HammerHead"));
	RageVFX->SetAsset(RageVFXSystem);
	SwingVFX->SetAsset(SwingVFXSystem);
	RageVFX->DeactivateImmediate();
	SwingVFX->DeactivateImmediate();
}



// Called every frame
void UHammer::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UHammer::OnPlayerRageUsed()
{
	if (RageVFX)
	{
		RageVFX->Activate(true);
	}
}

void UHammer::OnPlayerRageEmptied()
{
	if (RageVFX)
	{
		RageVFX->Deactivate();
	}
}

