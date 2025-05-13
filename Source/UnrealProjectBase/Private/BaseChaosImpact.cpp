// Fill out your copyright notice in the Description page of Project Settings.

#include "BaseChaosImpact.h"

#include "FMODBlueprintStatics.h"
#include "Data/ImpactData.h"
#include "Environment/Pushable.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NiagaraFunctionLibrary.h"


// Called when the game starts or when spawned
ABaseChaosImpact::ABaseChaosImpact()
{
	PrimaryActorTick.bCanEverTick = true;

	// init components
	RadialVector = CreateDefaultSubobject<URadialVector>("Radial Vector");
	CullingField = CreateDefaultSubobject<UCullingField>("Culling Field");
	RadialFalloff = CreateDefaultSubobject<URadialFalloff>("Radial Falloff");
	FieldSystemComponent = CreateDefaultSubobject<UFieldSystemComponent>("Field System");

	SetRootComponent(FieldSystemComponent);
}

void ABaseChaosImpact::Initialize(const UImpactData* ImpactParams)
{
	ImpactData = ImpactParams;
}

void ABaseChaosImpact::BeginPlay()
{
	Super::BeginPlay();
}

void ABaseChaosImpact::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

TArray<AActor*> ABaseChaosImpact::ImpactGetOverlappingActors() const
{
	if (!ImpactData)
	{
		UE_LOG(LogTemp, Error, TEXT("ImpactData is NULL"));
		return {};
	}

	TArray<class AActor*> OverlappedActors;
	
	switch (ImpactData->ChaosExplosionType)
	{
	case EChaosExplosionType::Radial:
		{
			UKismetSystemLibrary::SphereOverlapActors(GetWorld(),
				GetActorLocation(),
				ImpactData->Radius,
				CollisionProfilesToHit,
				nullptr,
				{},
				OverlappedActors
				);
		}
	case EChaosExplosionType::Box:
		{
			UKismetSystemLibrary::BoxOverlapActors(GetWorld(),
				GetActorLocation(),
				ImpactData->BoxExtents,
				CollisionProfilesToHit,
				nullptr,
				{},
				OverlappedActors
				);
		}
	}

	return OverlappedActors;
}

void ABaseChaosImpact::StunInRadius()
{
	TArray<class AActor*> OverlappedActors = ImpactGetOverlappingActors();
	for (AActor* OverlappedActor : OverlappedActors)
	{
		UGameplayStatics::ApplyDamage(OverlappedActor,
			0,
			nullptr,
			this,
			nullptr
			);
	}
}

void ABaseChaosImpact::DamageInRadius()
{
	TArray<class AActor*> OverlappedActors = ImpactGetOverlappingActors();
	for (AActor* OverlappedActor : OverlappedActors)
	{
		if (OverlappedActor)
		{
			UGameplayStatics::ApplyDamage(OverlappedActor,
				ImpactData->ExplosionDamage,
				nullptr,
				this,
				nullptr
				);
		}
	}
}

void ABaseChaosImpact::CausePushInRadius()
{
	if (!ImpactData->PushableImpactData)
	{
		UE_LOG(LogTemp, Error, TEXT("Trying to push but PushableImpactData is NULL"));
		return;
	}
	
	TArray<class AActor*> OverlappedActors = ImpactGetOverlappingActors();
	for (AActor* OverlappedActor : OverlappedActors)
	{
		if (APushable* PushableActor = Cast<APushable>(OverlappedActor))
		{
			PushableActor->SendIt(this, ImpactData->PushForce, ImpactData->PushableImpactData);
		}
	}
}

void ABaseChaosImpact::CauseUniqueHitInRadius()
{
	// TArray<class AActor*> OverlappedActors = ImpactGetOverlappingActors();
	// for (AActor* OverlappedActor : OverlappedActors)
	// {
	// 	if (OverlappedActor)
	// 	UGameplayStatics::ApplyDamage(OverlappedActor,
	// 		ImpactData->ExplosionDamage,
	// 		nullptr,
	// 		this,
	// 		nullptr
	// 		);
	// }
}

void ABaseChaosImpact::ChaosExplosion()
{
	switch (ImpactData->ChaosExplosionType)
	{
	case EChaosExplosionType::Radial:
		{
			RadialFalloff->SetRadialFalloff(ImpactData->ChaosDamage,
				1.0f,
				1.0f,
				0.0f,
				ImpactData->Radius,
				GetActorLocation(),
				Field_FallOff_None);
			
			FieldSystemComponent->ApplyPhysicsField(true,
				Field_ExternalClusterStrain,
				FieldSystemMetaDataFilter,
				RadialFalloff);

			RadialVector->SetRadialVector(ImpactData->ExplosionForce,
				GetActorLocation());

			CullingField->SetCullingField(RadialFalloff,
				RadialVector,
				Field_Culling_Outside);
		}
	case EChaosExplosionType::Box:
		{
			BoxFalloff->SetBoxFalloff(ImpactData->ChaosDamage,
				1.0f,
				1.0f,
				0.0f,
				UKismetMathLibrary::MakeTransform(
					GetActorLocation(),
					GetActorRotation(),
					ImpactData->BoxExtents),
				Field_FallOff_None);

			FieldSystemComponent->ApplyPhysicsField(true,
				Field_ExternalClusterStrain,
				FieldSystemMetaDataFilter,
				BoxFalloff);

			const FVector LaunchDirection = GetActorForwardVector().RotateAngleAxis(ImpactData->ForceAngleFromHorizontal,GetActorRightVector());
			UniformVector->SetUniformVector(ImpactData->ExplosionForce,
				LaunchDirection);
			
			CullingField->SetCullingField(BoxFalloff,
				UniformVector,
				Field_Culling_Outside);
		}
	}

	ChaosExplosionEffects();
	Destroy();
}

void ABaseChaosImpact::ChaosExplosionEffects()
{
	UFMODBlueprintStatics::PlayEventAtLocation(GetWorld(),
		ImpactData->HitFMODEvent,
		GetActorTransform(),
		true);

	UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(),
		ImpactData->ExplosionVfx,
		GetActorLocation());

	if (ImpactData->bShowDebug)
	{
		switch (ImpactData->ChaosExplosionType)
		{
		case EChaosExplosionType::Radial:
			{
				UKismetSystemLibrary::DrawDebugSphere(GetWorld(),
					GetActorLocation(),
					ImpactData->Radius);
			}
		case EChaosExplosionType::Box:
			{
				UKismetSystemLibrary::DrawDebugBox(GetWorld(),
					GetActorLocation(),
					ImpactData->BoxExtents,
					FColor::White,
					GetActorRotation());
			}
		}
	}
}