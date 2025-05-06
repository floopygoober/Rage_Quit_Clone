// Fill out your copyright notice in the Description page of Project Settings.

#include "BaseChaosImpact.h"
#include "Kismet/KismetSystemLibrary.h"

// Sets default values
ABaseChaosImpact::ABaseChaosImpact()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// create components
	SetRootComponent(FieldSystemComponent);
}

// Called when the game starts or when spawned
void ABaseChaosImpact::BeginPlay()
{
	Super::BeginPlay();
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
	// UKismetSystemLibrary::SphereOverlapActors()
}

void ABaseChaosImpact::ChaosExplosion()
{
}

void ABaseChaosImpact::CausePushInRadius()
{
}
