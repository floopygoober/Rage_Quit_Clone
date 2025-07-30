// Fill out your copyright notice in the Description page of Project Settings.


#include "WaypointGraph.h"

#include "AIWaypoint.h"
#include "Components/BillboardComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AWaypointGraph::AWaypointGraph()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
#if WITH_EDITOR
	PlacementBillboard = CreateDefaultSubobject<UBillboardComponent>("PlacementBillboard");
	PlacementBillboard->SetupAttachment(RootComponent);
	
	ConstructorHelpers::FObjectFinder<UTexture2D> Texture(TEXT("/Script/Engine.Texture2D'/Game/Game/Art/UI/Diagetics/graph.graph'"));
	if (Texture.Succeeded())
	{
		PlacementBillboard->SetSprite(Texture.Object);
	}
#endif
}

// Called when the game starts or when spawned
void AWaypointGraph::BeginPlay()
{
	Super::BeginPlay();
	InitWaypointGraph();
}

// Called every frame
void AWaypointGraph::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWaypointGraph::InitWaypointGraph()
{
	for (AAIWaypoint* Waypoint : Waypoints)
	{
		if (IsValid(Waypoint) && Waypoint->bMakeAutomaticConnection)
		{
			for (AAIWaypoint* SecondWaypoint : Waypoints)
			{
				if (IsValid(SecondWaypoint) && SecondWaypoint != Waypoint)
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

const AAIWaypoint* AWaypointGraph::GetClosestValidWaypoint(const FVector CheckPosition)
{
	float ClosestWaypointDistSqr = INFINITY;
	const AAIWaypoint* ClosestWaypoint = nullptr;

	for (const AAIWaypoint* Waypoint : Waypoints)
	{
		if (FVector::DistSquared(CheckPosition, Waypoint->GetActorLocation()) < ClosestWaypointDistSqr && Waypoint->bIsAvailable)
		{
			ClosestWaypoint = Waypoint;
			ClosestWaypointDistSqr = FVector::DistSquared(CheckPosition, ClosestWaypoint->GetActorLocation());
		}
	}

	return ClosestWaypoint;
}

// This will return nullptr if there are no connected waypoints
// probably should be in the encounter, taking a starting input parameter
AAIWaypoint* AWaypointGraph::GetBestWaypoint(AAIWaypoint* StartingWaypoint)
{
	const APawn* Player = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!Player)
	{
		UE_LOG(LogTemp, Error, TEXT("Player is null in GetBestWaypoint()"));
		return nullptr;
	}

	if (!StartingWaypoint) return nullptr;
	
	const FVector PlayerLoc = Player->GetActorLocation();
	float PlayerToPathDist = 0;
	AAIWaypoint* BestWaypoint = nullptr;

	for (AAIWaypoint* Waypoint : StartingWaypoint->ConnectedWaypoints)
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
