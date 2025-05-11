// Fill out your copyright notice in the Description page of Project Settings.

#include "BaseChaosImpact.h"

#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

// Called when the game starts or when spawned


void ABaseChaosImpact::BeginPlay()
{
	Super::BeginPlay();
}


ABaseChaosImpact::ABaseChaosImpact()
{
	PrimaryActorTick.bCanEverTick = true;

	// init components
	RadialVector = CreateDefaultSubobject<URadialVector>("Radial Vector");
	CullingField = CreateDefaultSubobject<UCullingField>("Culling Field");
	RadialFalloff = CreateDefaultSubobject<URadialFalloff>("Radial Falloff");
	FieldSystemComponent = CreateDefaultSubobject<UFieldSystemComponent>("Field System");
}

void ABaseChaosImpact::Initialize(float NewRadius, float NewExplosionForce, float NewDamage, float NewChaosDamage,
                                  TArray<TEnumAsByte<EObjectTypeQuery>>& NewCollisionProfilesToHit)
{
	Radius = NewRadius;
	ExplosionForce = NewExplosionForce;
	Damage = NewDamage;
	ChaosDamage = NewChaosDamage;
	CollisionProfilesToHit = NewCollisionProfilesToHit;
}

// Called every frame
void ABaseChaosImpact::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABaseChaosImpact::StunInRadius()
{
}

void ABaseChaosImpact::DamageInRadius()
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

void ABaseChaosImpact::ChaosExplosion()
{
}

void ABaseChaosImpact::CausePushInRadius()
{
}
