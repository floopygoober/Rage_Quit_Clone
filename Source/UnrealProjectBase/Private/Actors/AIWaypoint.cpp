// Fill out your copyright notice in the Description page of Project Settings.


#include "AIWaypoint.h"


// Sets default values
AAIWaypoint::AAIWaypoint()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PlacementSphere = CreateDefaultSubobject<USphereComponent>("PlacementSphere");
	ConnectionSphere = CreateDefaultSubobject<USphereComponent>("ConnectionSphere");
}

// Called when the game starts or when spawned
void AAIWaypoint::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AAIWaypoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}