// Fill out your copyright notice in the Description page of Project Settings.

#include "BaseChaosImpact.h"

#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

// Sets default values
ABaseChaosImpact::ABaseChaosImpact()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ABaseChaosImpact::BeginPlay()
{
	Super::BeginPlay();
}

ABaseChaosImpact::ABaseChaosImpact(float NewRadius, float NewExplosionForce, float NewDamage, float NewChaosDamage)
{
	PrimaryActorTick.bCanEverTick = true;

	Radius = NewRadius;
	ExplosionForce = NewExplosionForce;
	Damage = NewDamage;
	ChaosDamage = NewChaosDamage;
	
	// create components
	SetRootComponent(FieldSystemComponent);
}

// Called every frame
void ABaseChaosImpact::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABaseChaosImpact::StunInRadius(const TArray<TEnumAsByte<EObjectTypeQuery>>& CollisionProfilesToHit)
{
}

void ABaseChaosImpact::DamageInRadius(const TArray<TEnumAsByte<EObjectTypeQuery>>& CollisionProfilesToHit)
{
	TArray<class AActor*> OverlappedActors;
	const TArray<AActor*> ActorsToIgnore;
	
	UKismetSystemLibrary::SphereOverlapActors(GetWorld(), 
		GetActorLocation(), 
		Radius, 
		CollisionProfilesToHit,
		nullptr,
		ActorsToIgnore,
		OverlappedActors
		);

	for (AActor* OverlappedActor : OverlappedActors)
	{
		UGameplayStatics::ApplyDamage(OverlappedActor,
			Damage,
			nullptr,
			nullptr,
			nullptr
			);
	}
}

void ABaseChaosImpact::ChaosExplosion(const TArray<TEnumAsByte<EObjectTypeQuery>>& CollisionProfilesToHit)
{
}

void ABaseChaosImpact::CausePushInRadius(const TArray<TEnumAsByte<EObjectTypeQuery>>& CollisionProfilesToHit)
{
}
