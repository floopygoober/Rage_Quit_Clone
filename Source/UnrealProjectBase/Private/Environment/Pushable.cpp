// Fill out your copyright notice in the Description page of Project Settings.


#include "Environment/Pushable.h"

#include "FMODBlueprintStatics.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
APushable::APushable()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// create components
	if (Mesh = Cast<UStaticMeshComponent>(GetComponentByClass(UStaticMeshComponent::StaticClass())); !Mesh)
	{
		Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	}
	if (Swoosh = Cast<UFMODAudioComponent>(GetComponentByClass(UFMODAudioComponent::StaticClass())); !Swoosh)
	{
		Swoosh = CreateDefaultSubobject<UFMODAudioComponent>("Swoosh");
	}
	if (TravelTrail = Cast<UNiagaraComponent>( GetComponentByClass(UNiagaraComponent::StaticClass())); !TravelTrail)
	{
		TravelTrail = CreateDefaultSubobject<UNiagaraComponent>("TravelTrail");
	}
	
	RootComponent = Mesh;

	// bind events
	OnActorHit.AddDynamic(this, &APushable::OnHit);
}

// Called when the game starts or when spawned
void APushable::BeginPlay()
{
	Super::BeginPlay();
	
}

void APushable::OnHit(AActor* HitActor,
	AActor* OtherActor,
	FVector NormalImpulse,
	const FHitResult& Hit)
{
	if (bIsTravelling)
	{
		// if angle between down vector and collision is greater than MinDownAngle,
		// prevents exploding on contact with floor
		if (UKismetMathLibrary::DegAcos(UE::Geometry::Dot(Hit.Normal, GetActorUpVector())) >= MinDownAngleToHit)
		{
			UClass* PlayerClass = LoadClass<AActor>(nullptr, TEXT("/Game/Prototype/Blueprints/Characters/Player/BP_FirstPersonCharacter.BP_FirstPersonCharacter_C"));
			
			if (HitActor->GetClass() != PlayerClass)
			{
				Swoosh->Stop();
				const TObjectPtr<ABaseChaosImpact> Impact = Cast<ABaseChaosImpact>(
					GetWorld()->SpawnActor(bIsRageSend ? RageHitImpulse : HitImpulse));
				Impact->StunInRadius();
				Impact->DamageInRadius();
				Impact->ChaosExplosion();
				UFMODBlueprintStatics::PlayEventAtLocation(GetWorld(), HitSound, GetTransform(), true);
			}
			Destroy();
		}
	}
}

void APushable::SendIt(AActor* Sender, const bool RageSend)
{
	if (!bIsSent)
	{
		bIsRageSend = RageSend;
		bIsTravelling = true;
		Swoosh->Play();
	}
}

void APushable::OnMouseEnter_Implementation()
{
	IInteractable::OnMouseEnter_Implementation();
}

void APushable::OnMouseExit_Implementation()
{
	IInteractable::OnMouseExit_Implementation();
}

void APushable::Interact_Implementation()
{
	return;
}

// Called every frame
void APushable::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

