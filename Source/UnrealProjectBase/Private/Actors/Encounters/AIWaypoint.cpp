// Fill out your copyright notice in the Description page of Project Settings.


#include "AIWaypoint.h"

#include "Encounter.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AAIWaypoint::AAIWaypoint()
{
	// Set this actor to call Tick() every frame.
	// You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PlacementSphere = CreateDefaultSubobject<USphereComponent>("PlacementSphere");
	PlacementSphere->SetupAttachment(RootComponent);
	ConnectionSphere = CreateDefaultSubobject<USphereComponent>("ConnectionSphere");
	ConnectionSphere->SetupAttachment(RootComponent);
	ConnectionSphere->SetSphereRadius(300.0f);
}

// Called when the game starts or when spawned
void AAIWaypoint::BeginPlay()
{
	Super::BeginPlay();
}

void AAIWaypoint::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (EncounterManagerRef)
	{
		EncounterManagerRef->Waypoints.Add(this);
	}
}

// Called every frame
void AAIWaypoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// This will return nullptr if there are no connected waypoints
// probably should be in the encounter, taking a starting input parameter
AAIWaypoint* AAIWaypoint::GetBestWaypoint()
{
	const APawn* Player = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!Player)
	{
		UE_LOG(LogTemp, Error, TEXT("Player is null in GetBestWaypoint()"));
		return nullptr;
	}
	
	const FVector PlayerLoc = Player->GetActorLocation();
	float PlayerToPathDist = 0;
	AAIWaypoint* BestWaypoint = nullptr;

	for (AAIWaypoint* Waypoint : ConnectedWaypoints)
	{
		const float TempPlayerToPathDist = FMath::PointDistToSegmentSquared(PlayerLoc, GetActorLocation(), Waypoint->GetActorLocation());
		if (TempPlayerToPathDist > PlayerToPathDist && Waypoint->bIsAvailable)
		{
			BestWaypoint = Waypoint;
			PlayerToPathDist = TempPlayerToPathDist;
		}
	}

	return BestWaypoint;
}
