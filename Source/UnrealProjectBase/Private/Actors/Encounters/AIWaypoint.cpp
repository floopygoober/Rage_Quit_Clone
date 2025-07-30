// Fill out your copyright notice in the Description page of Project Settings.


#include "AIWaypoint.h"

#include "Encounter.h"
#include "Components/BillboardComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AAIWaypoint::AAIWaypoint()
{
	// Set this actor to call Tick() every frame.
	// You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	ConnectionSphere = CreateDefaultSubobject<USphereComponent>("ConnectionSphere");
	ConnectionSphere->SetupAttachment(RootComponent);
	ConnectionSphere->SetSphereRadius(300.0f);
	ConnectionSphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);

#if WITH_EDITOR
	PlacementBillboard = CreateDefaultSubobject<UBillboardComponent>("PlacementBillboard");
	PlacementBillboard->SetupAttachment(ConnectionSphere);
	PlacementBillboard->AddRelativeLocation(FVector(0.0f, 0.0f, 35.0f));
	ConstructorHelpers::FObjectFinder<UTexture2D> Texture(TEXT("/Script/Engine.Texture2D'/Engine/EditorResources/S_Trigger.S_Trigger'"));
	if (Texture.Succeeded())
	{
		PlacementBillboard->SetSprite(Texture.Object);
	}
#endif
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


