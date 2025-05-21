// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Hammer.h"

#include "NiagaraComponent.h"
#include "Actors/PlayerCharacter.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
AHammer::AHammer()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryActorTick.bCanEverTick = true;

	// create components
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->RegisterComponent();
	Mesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	RootComponent = Mesh;
	
	RageVFX = CreateDefaultSubobject<UNiagaraComponent>(TEXT("RageVFX"));
	RageVFX->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	RageVFX->RegisterComponent();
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
			PlayerCharacter->OnRageUsed.AddDynamic(this, &AHammer::OnPlayerRageUsed);
			PlayerCharacter->OnRageEmptied.AddDynamic(this, &AHammer::OnPlayerRageEmptied);
		}
	}

	if (RageVFX) RageVFX->SetActive(false);
}



// Called every frame
void AHammer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// ...
}

void AHammer::OnPlayerRageUsed()
{
	if (RageVFX)
	{
		RageVFX->ResetSystem();
		RageVFX->SetActive(true);
	}
}

void AHammer::OnPlayerRageEmptied()
{
	if (RageVFX)
	{
		RageVFX->SetActive(false);
	}
}

