// Fill out your copyright notice in the Description page of Project Settings.

#include "BaseChaosImpact.h"

#include "FMODBlueprintStatics.h"
#include "Data/ImpactData.h"
#include "Environment/Pushable.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/HealthComponent.h"
#include "Interfaces/Stunable.h"


// Called when the game starts or when spawned
ABaseChaosImpact::ABaseChaosImpact()
{
	PrimaryActorTick.bCanEverTick = true;

	// init components
	// fields don't need to be parented/ set transform
	FieldSystemMetaDataFilter = CreateDefaultSubobject<UFieldSystemMetaDataFilter>("Field System Meta Data Filter");
	FieldSystemComponent = CreateDefaultSubobject<UFieldSystemComponent>("Field System");
	CullingField = CreateDefaultSubobject<UCullingField>("Culling Field");
	
	RadialVector = CreateDefaultSubobject<URadialVector>("Radial Vector");
	RadialFalloff = CreateDefaultSubobject<URadialFalloff>("Radial Falloff");

	BoxFalloff = CreateDefaultSubobject<UBoxFalloff>("Box Falloff");
	UniformVector = CreateDefaultSubobject<UUniformVector>("Uniform Vector");
	
	SetRootComponent(FieldSystemComponent);

	FieldSystemComponent->bIsWorldField = true;
	
	// set up field meta data filter to bypass default filter
	FieldSystemMetaDataFilter->SetMetaDataFilterType(Field_Filter_All,
		Field_Object_All,
		Field_Position_CenterOfMass);
}

const TArray<TEnumAsByte<EObjectTypeQuery>>& ABaseChaosImpact::GetObjectTypesToHit()
{
	static const TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = {
		UEngineTypes::ConvertToObjectType(ECC_WorldDynamic),
		UEngineTypes::ConvertToObjectType(ECC_PhysicsBody),
		UEngineTypes::ConvertToObjectType(ECC_Pawn),
		UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel2), // Player?
		UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel4), // Enemy
		UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel9)  // Coworker
	};

	return ObjectTypes;
}

// returns overlapped actors
TArray<AActor*> ABaseChaosImpact::Initialize(UImpactData* ImpactParams, const TArray<AActor*>& RunningTrackedActors, const float NewScalingFactor)
{
	if (!GetInstigator()) UE_LOG(LogTemp, Warning, TEXT("ChaosImpact initialized but has no instigator"));
	// dependency injections
	ImpactData = ImpactParams;
	ScalingFactor = NewScalingFactor;
	ActorsToIgnore = RunningTrackedActors;
	ImpactGetOverlappingActors();
	return OverlappedActors;
}

void ABaseChaosImpact::BeginPlay()
{
	Super::BeginPlay();
}

void ABaseChaosImpact::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABaseChaosImpact::DoAllActions()
{
	// sort of master explosion function, rather than calling all functions in sequentially in blueprint
	if (!ImpactData) return;
	// NOTE: bad code i wrote depends on stun being called prior to damage. keep that in mind please
	if (EnumHasAnyFlags(static_cast<EExplosionActionFlags>(ImpactData->ExplosionActions), EExplosionActionFlags::Stun)) StunInRadius();
	if (EnumHasAnyFlags(static_cast<EExplosionActionFlags>(ImpactData->ExplosionActions), EExplosionActionFlags::Damage)) DamageInRadius();
	if (EnumHasAnyFlags(static_cast<EExplosionActionFlags>(ImpactData->ExplosionActions), EExplosionActionFlags::Push)) CausePushInRadius();
	if (EnumHasAnyFlags(static_cast<EExplosionActionFlags>(ImpactData->ExplosionActions), EExplosionActionFlags::ExplodePrinter)) ExplodePrinterInRadius();
	if (EnumHasAnyFlags(static_cast<EExplosionActionFlags>(ImpactData->ExplosionActions), EExplosionActionFlags::Explosion)) ChaosExplosion();
	if (!EnumHasAnyFlags(static_cast<EExplosionActionFlags>(ImpactData->ExplosionActions), EExplosionActionFlags::Explosion)) Destroy();
}

void ABaseChaosImpact::DoAllActionsWithDelay(float Delay)
{
	// same as above, just with optional delay
	// could just merge into one with 0 delay default... doesn't feel right
	FTimerHandle TimerHandle;

	if (Delay <= 0.0f)
	{
		DoAllActions();
		return;
	}
	
	GetWorldTimerManager().SetTimer(TimerHandle,
		this,
		&ABaseChaosImpact::DoAllActions,
		Delay,
		false);
}

TArray<AActor*> ABaseChaosImpact::ImpactGetOverlappingActors()
{
	// get all obverlapping actors.
	// collision profiles is available to edit, but for now no need has arisen
	if (!ImpactData)
	{
		UE_LOG(LogTemp, Error, TEXT("ImpactData is NULL"));
		return {};
	}

	switch (ImpactData->ChaosExplosionType)
	{
	case EExplosionTypes::Radial:
		{
			UKismetSystemLibrary::SphereOverlapActors(
				GetWorld(),
				GetActorLocation(),
				ImpactData->Radius * ScalingFactor,
				GetObjectTypesToHit(),
				nullptr,
				ActorsToIgnore,
				OverlappedActors
				);
			break;
		}
	case EExplosionTypes::Box:
		{
			UKismetSystemLibrary::BoxOverlapActors(
				GetWorld(),
				GetActorLocation(),
				ImpactData->BoxExtents * ScalingFactor,
				GetObjectTypesToHit(),
				nullptr,
				ActorsToIgnore,
				OverlappedActors
				);
			break;
		}
	}

	return OverlappedActors;
}

void ABaseChaosImpact::StunInRadius()
{
	if (OverlappedActors.IsEmpty()) return;
	
	for (AActor* OverlappedActor : OverlappedActors)
	{
		if (GetInstigator() && GetInstigator() != OverlappedActor)
		{
			if (OverlappedActor->GetClass()->ImplementsInterface(UStunable::StaticClass()))
			{
				IStunable::Execute_ApplyStun(OverlappedActor);
			}
		}
	}
}

void ABaseChaosImpact::DamageInRadius()
{
	if (OverlappedActors.IsEmpty()) return;

	for (AActor* OverlappedActor : OverlappedActors)
	{
		if (GetInstigator() && GetInstigator() != OverlappedActor)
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
			if (GetInstigator())
			{
				PushableActor->SendIt(GetInstigator(),
					ImpactData->PushDistance,
					ImpactData->PushDuration,
					ImpactData->PushableImpactData,
					ImpactData->IsRageImpact);
			}
		}
	}
}

void ABaseChaosImpact::ExplodePrinterInRadius()
{
	if (OverlappedActors.IsEmpty()) return;

	for (AActor* OverlappedActor : OverlappedActors)
	{
		if (APushable* PushableActor = Cast<APushable>(OverlappedActor))
		{
			if (!PushableActor->GetInstigator())
			{
				// make sure to set the new impact params of the pushable
				PushableActor->HitImpactParams = ImpactData->PushableImpactData;
				PushableActor->Explode();
			}
		}
	}
}

/*
this is a dual-purpose function
firstly, apply an external strain to forcibly break any chaos objects
then, create a vector field culled to the size of the explosion
apply linear impulse to objects in field
 */
void ABaseChaosImpact::ChaosExplosion()
{
	if (!ImpactData)
	{
		UE_LOG(LogTemp, Warning, TEXT("Calling chaos explosion without setting impact data."));
		return;
	}

	// check for static meshes that can be swapped with a geo collection
	// for (AActor* OverlappedActor : OverlappedActors)
	// {
	// 	if (APushable* PushableActor = Cast<APushable>(OverlappedActor))
	// 	{
	// 		if (!PushableActor->GetInstigator())
	// 		{
	// 			// make sure to set the new impact params of the pushable
	// 			PushableActor->HitImpactParams = ImpactData->PushableImpactData;
	// 			PushableActor->Explode();
	// 		}
	// 	}
	// }
	
	switch (ImpactData->ChaosExplosionType)
	{
	case EExplosionTypes::Radial:
		{
			RadialFalloff->SetRadialFalloff(ImpactData->ChaosDamage,
				1.0f,
				1.0f,
				0.0f,
				ImpactData->Radius * ScalingFactor,
				GetActorLocation(),
				Field_FallOff_None);
			
			FieldSystemComponent->ApplyPhysicsField(true,
				Field_ExternalClusterStrain,
				FieldSystemMetaDataFilter,
				RadialFalloff);

			// FIXME: currently under too much pressure to do a cleaner version of this
			if (ImpactData->bPureVert)
			{
				UniformVector->SetUniformVector(ImpactData->ExplosionForce,
					FVector::UpVector);
					
				CullingField->SetCullingField(RadialFalloff,
			UniformVector,
			Field_Culling_Outside);

				FieldSystemComponent->ApplyPhysicsField(true,
					Field_LinearVelocity,
					FieldSystemMetaDataFilter,
					CullingField);
			}
			else
			{
				RadialVector->SetRadialVector(ImpactData->ExplosionForce,
					GetActorLocation());

				CullingField->SetCullingField(RadialFalloff,
					RadialVector,
					Field_Culling_Outside);

				FieldSystemComponent->ApplyPhysicsField(true,
					Field_LinearVelocity,
					FieldSystemMetaDataFilter,
					CullingField);
			}
			
			break;
		}
	case EExplosionTypes::Box:
		{
			BoxFalloff->SetBoxFalloff(ImpactData->ChaosDamage,
				1.0f,
				1.0f,
				0.0f,
				// FIXME: comment why there's the 50.0f in there?
				
				FTransform(
					GetActorRotation(),
					GetActorLocation(),
					ImpactData->BoxExtents / 50.0f * ScalingFactor),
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
				Field_LinearVelocity,
				FieldSystemMetaDataFilter,
				CullingField);
			break;
		}
	}

	ChaosExplosionEffects();
	Destroy();
}


/**
 * play sound
 * spawn vfx
 * draw debug
 */
void ABaseChaosImpact::ChaosExplosionEffects() const
{
	if (!ImpactData) return;

	if (ImpactData->ExplosionVfx)
	{
		TWeakObjectPtr ExplosionVFX = UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(),
			ImpactData->ExplosionVfx,
			GetActorLocation(),
			GetActorRotation()
			);

		// delay enabling collisions on the paper 
		FTimerHandle PaperCollisionTimer;
		TWeakObjectPtr WeakThis = this;
		GetWorldTimerManager().SetTimer(
			PaperCollisionTimer,
			FTimerDelegate::CreateLambda([ExplosionVFX, WeakThis]()
			{
				if (ExplosionVFX.IsValid())
				{
					ExplosionVFX->SetBoolParameter("Collision", true);
				}
			}),
			0.25f,
			false
		);
	}
	
	if (ImpactData->WorldCameraShake)
	{
		UGameplayStatics::PlayWorldCameraShake(
			GetWorld(),
			ImpactData->WorldCameraShake,
			GetActorLocation(),
			0.0f,
			ImpactData->CameraShakeOuterRadius,
			ImpactData->CameraShakeFalloff
			);
	}

	if (ImpactData->SoundEvent)
	{
		FFMODEventInstance ExplosionSound = UFMODBlueprintStatics::PlayEventAtLocation(
			GetWorld(),
			ImpactData->SoundEvent,
			GetActorTransform(),
			true);
	
		ExplosionSound.Instance->release();
	}

	if (ImpactData->bShowDebug)
	{
		switch (ImpactData->ChaosExplosionType)
		{
		case EExplosionTypes::Radial:
			{
				UKismetSystemLibrary::DrawDebugSphere(GetWorld(),
					GetActorLocation(),
					ImpactData->Radius * ScalingFactor,
					12,
					FColor::White,
					5.0f);
				break;
			}
		case EExplosionTypes::Box:
			{
				UKismetSystemLibrary::DrawDebugBox(GetWorld(),
					GetActorLocation(),
					ImpactData->BoxExtents * ScalingFactor,
					FColor::White,
					GetActorRotation(),
					5.0f);
				break;
			}
		}
	}
}
