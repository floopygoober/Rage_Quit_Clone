// Fill out your copyright notice in the Description page of Project Settings.


#include "Encounter.h"

#include "AIWaypoint.h"


// Sets default values
AEncounter::AEncounter()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AEncounter::BeginPlay()
{
	Super::BeginPlay();

	InitializeWaypoints();
}

// Called every frame
void AEncounter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEncounter::InitializeWaypoints()
{
	for (TObjectPtr<AAIWaypoint> Waypoint : Waypoints)
	{
		if (Waypoint && Waypoint->bMakeAutomaticConnection)
		{
			for (TObjectPtr<AAIWaypoint> SecondWaypoint : Waypoints)
			{
				if (SecondWaypoint != Waypoint)
				{
					if (Waypoint->GetDistanceTo(SecondWaypoint) <= WaypointAutoConnectDistance)
					{
						Waypoint->ConnectedWaypoints.Add(SecondWaypoint);
						SecondWaypoint->ConnectedWaypoints.Add(Waypoint);
					}
				}
			}
		}
	}
}

AAIWaypoint* AEncounter::GetClosestValidWaypoint(FVector CheckPosition)
{
	float ClosestWaypointDistSqr = INFINITY;
	AAIWaypoint* ClosestWaypoint = nullptr;

	for (AAIWaypoint* Waypoint : Waypoints)
	{
		if (FVector::DistSquared(CheckPosition, Waypoint->GetActorLocation()) < ClosestWaypointDistSqr && Waypoint->bIsAvailable)
		{
			ClosestWaypoint = Waypoint;
			ClosestWaypointDistSqr = FVector::DistSquared(CheckPosition, ClosestWaypoint->GetActorLocation());
		}
	}

	return ClosestWaypoint;
}