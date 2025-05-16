// Fill out your copyright notice in the Description page of Project Settings.

#include "BaseChaosImpact.h"

#include "FMODBlueprintStatics.h"
#include "Data/ImpactData.h"
#include "Environment/Pushable.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/BoxComponent.h"


// Called when the game starts or when spawned
ABaseChaosImpact::ABaseChaosImpact()
{
	PrimaryActorTick.bCanEverTick = true;

	// init components
	FieldSystemMetaDataFilter = CreateDefaultSubobject<UFieldSystemMetaDataFilter>("Field System Meta Data Filter");
	FieldSystemComponent = CreateDefaultSubobject<UFieldSystemComponent>("Field System");
	CullingField = CreateDefaultSubobject<UCullingField>("Culling Field");
	
	RadialVector = CreateDefaultSubobject<URadialVector>("Radial Vector");
	RadialFalloff = CreateDefaultSubobject<URadialFalloff>("Radial Falloff");

	BoxFalloff = CreateDefaultSubobject<UBoxFalloff>("Box Falloff");
	UniformVector = CreateDefaultSubobject<UUniformVector>("Uniform Vector");
	
	SetRootComponent(FieldSystemComponent);

	FieldSystemMetaDataFilter->SetMetaDataFilterType(Field_Filter_All,
		Field_Object_All,
		Field_Position_CenterOfMass);
}

void ABaseChaosImpact::Initialize(UImpactData* ImpactParams, const FVector Rescale)
{
	ImpactData = ImpactParams;
	AttackScale = Rescale;
}

void ABaseChaosImpact::DoAllActions()
{
	if (!ImpactData) return;
	if (EnumHasAnyFlags(static_cast<EExplosionActionFlags>(ImpactData->ExplosionActions), EExplosionActionFlags::Damage)) DamageInRadius();
	if (EnumHasAnyFlags(static_cast<EExplosionActionFlags>(ImpactData->ExplosionActions), EExplosionActionFlags::Push)) CausePushInRadius();
	if (EnumHasAnyFlags(static_cast<EExplosionActionFlags>(ImpactData->ExplosionActions), EExplosionActionFlags::Explosion)) ChaosExplosion();
	if (!EnumHasAnyFlags(static_cast<EExplosionActionFlags>(ImpactData->ExplosionActions), EExplosionActionFlags::Explosion)) Destroy();
}

void ABaseChaosImpact::DoAllActionsWithDelay(float Delay)
{
	FTimerHandle TimerHandle;

	GetWorldTimerManager().SetTimer(TimerHandle,
		this,
		&ABaseChaosImpact::DoAllActions,
		Delay,
		false);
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
	case EExplosionTypes::Radial:
		{
			UKismetSystemLibrary::SphereOverlapActors(GetWorld(),
				GetActorLocation(),
				ImpactData->Radius,
				CollisionProfilesToHit,
				nullptr,
				{},
				OverlappedActors
				);
			break;
		}
	case EExplosionTypes::Box:
		{
			UKismetSystemLibrary::BoxOverlapActors(GetWorld(),
				GetActorLocation(),
				ImpactData->BoxExtents * AttackScale,
				CollisionProfilesToHit,
				nullptr,
				{},
				OverlappedActors
				);
			break;
		}
	}

	
	return OverlappedActors;
}

void ABaseChaosImpact::StunInRadius()
{
	TArray<class AActor*> OverlappedActors = ImpactGetOverlappingActors();
	if (OverlappedActors.IsEmpty()) return;
	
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
	if (OverlappedActors.IsEmpty()) return;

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
	TArray<class AActor*> OverlappedActors = ImpactGetOverlappingActors();
	if (OverlappedActors.IsEmpty()) return;
	
	if (ImpactData->PushableImpactData == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Trying to push but PushableImpactData is NULL"));
		return;
	}
	
	for (AActor* OverlappedActor : OverlappedActors)
	{
		if (APushable* PushableActor = Cast<APushable>(OverlappedActor))
		{
			PushableActor->SendIt(GetInstigator(), ImpactData->PushForce, ImpactData->PushableImpactData);
		}
	}
}

void ABaseChaosImpact::ChaosExplosion()
{
	if (!ImpactData)
	{
		UE_LOG(LogTemp, Warning, TEXT("Calling chaos explosion without setting impact data."));
		return;
	}
	
	switch (ImpactData->ChaosExplosionType)
	{
	case EExplosionTypes::Radial:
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

			FieldSystemComponent->ApplyPhysicsField(true,
				Field_LinearImpulse,
				FieldSystemMetaDataFilter,
				CullingField);
			break;
		}
	case EExplosionTypes::Box:
		{
			BoxFalloff->SetBoxFalloff(ImpactData->ChaosDamage,
				1.0f,
				1.0f,
				0.0f,
				UKismetMathLibrary::MakeTransform(
					GetActorLocation(),
					GetActorRotation(),
					ImpactData->BoxExtents * AttackScale / 50.0f),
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

			FieldSystemComponent->ApplyPhysicsField(true,
				Field_LinearImpulse,
				FieldSystemMetaDataFilter,
				CullingField);
			break;
		}
	}

	ChaosExplosionEffects();
	Destroy();
}

void ABaseChaosImpact::ChaosExplosionEffects() const
{
	if (!ImpactData) return;
	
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
		case EExplosionTypes::Radial:
			{
				UKismetSystemLibrary::DrawDebugSphere(GetWorld(),
					GetActorLocation(),
					ImpactData->Radius,
					12,
					FColor::White,
					5.0f);
				break;
			}
		case EExplosionTypes::Box:
			{
				UKismetSystemLibrary::DrawDebugBox(GetWorld(),
					GetActorLocation(),
					ImpactData->BoxExtents * AttackScale,
					FColor::White,
					GetActorRotation(),
					5.0f);
				break;
			}
		}
	}
}
