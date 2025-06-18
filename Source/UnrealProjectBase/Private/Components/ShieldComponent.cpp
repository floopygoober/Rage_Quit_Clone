// Fill out your copyright notice in the Description page of Project Settings.


#include "ShieldComponent.h"

#include "FMODBlueprintStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMaterialLibrary.h"

UShieldComponent::UShieldComponent()
{
	// if there's no static mesh, add a new one, make it a sphere
	// either way, set collision profile to be sure
	if (!GetStaticMesh())
	{
		if (ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere")); MeshAsset.Succeeded())
		{
			UStaticMeshComponent::SetStaticMesh(MeshAsset.Object);
		}
	}
	UPrimitiveComponent::SetNotifyRigidBodyCollision(true);
	UStaticMeshComponent::SetCollisionProfileName(TEXT("Shield"));

	//link onhit to launchplayer
	OnComponentHit.AddUniqueDynamic(this, &UShieldComponent::LaunchPlayer);
}

void UShieldComponent::BeginPlay()
{
	Super::BeginPlay();

	// create health component if there isn't already one
	if (AActor* Owner = GetOwner())
	{
		if (UHealthComponent* ExistingHealth = Owner->FindComponentByClass<UHealthComponent>(); !ExistingHealth)
		{
			// Dynamically add UHealthComponent at runtime
			if (UHealthComponent* NewHealth = NewObject<UHealthComponent>(Owner))
			{
				NewHealth->RegisterComponent();
				Owner->AddInstanceComponent(NewHealth); // Optional: for editor/serialization visibility
			}
		}
		
		Health = Cast<UHealthComponent>(GetOwner()->GetComponentByClass(UHealthComponent::StaticClass()));
		Health->SetOneSave(true);

		// Create dynamic material instance, set
		if (!ShieldMaterialDynamicInstance)
		{
			ShieldMaterialDynamicInstance = UKismetMaterialLibrary::CreateDynamicMaterialInstance(GetWorld(), GetMaterial(0));
		}
		SetMaterial(0, ShieldMaterialDynamicInstance);

		// connect to health take damage delegate
		Health->OnHealthChange.AddDynamic(this, &UShieldComponent::UpdateShieldValue);
		Health->OnDeath.AddDynamic(this, &UShieldComponent::ClearShield);
	}
}

void UShieldComponent::SetShieldActive(const bool bIsShieldUp)
{
	SetCollisionEnabled(bIsShieldUp ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
	SetVisibility(bIsShieldUp);

	if (!bIsShieldUp)
	{
		if (ShieldBreakVFX)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			ShieldBreakVFX,
			GetComponentLocation());
		}
		else
		{
			UE_LOG(LogTemp, Log,TEXT("ShieldBreakVFX not set in: %s"), *GetOwner()->GetName());
		}
		
		if (ShieldBreakSound)
		{
			FFMODEventInstance ShieldSound = UFMODBlueprintStatics::PlayEventAtLocation(
				GetWorld(),
				ShieldBreakSound,
				GetComponentTransform(),
				true);

			ShieldSound.Instance->release();
		}
		else
		{
			UE_LOG(LogTemp, Log,TEXT("ShieldBreakSound not set in: %s"), *GetOwner()->GetName());
		}
		if (ShieldBreakCameraShake)
		{
			UGameplayStatics::PlayWorldCameraShake(
				GetWorld(),
				ShieldBreakCameraShake,
				GetComponentLocation(),
				0,
				1000,
				0);
		}
		else
		{
			UE_LOG(LogTemp, Log,TEXT("ShieldBreakCameraShake not set in: %s"), *GetOwner()->GetName());
		}
		
		OnShieldBreak.Broadcast();
	}
	else
	{
		if (ShieldResetVFX)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			ShieldResetVFX,
			GetComponentLocation());
		}
		else
		{
			UE_LOG(LogTemp, Log,TEXT("ShieldResetVFX not set in: %s"), *GetOwner()->GetName());
		}
		
		if (ShieldResetSound)
		{
			FFMODEventInstance ShieldSound = UFMODBlueprintStatics::PlayEventAtLocation(
				GetWorld(),
				ShieldResetSound,
				GetComponentTransform(),
				true);

			ShieldSound.Instance->release();
		}
		else
		{
			UE_LOG(LogTemp, Log,TEXT("ShieldResetSound not set in: %s"), *GetOwner()->GetName());
		}
	}
}

void UShieldComponent::ClearShield()
{
	SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetVisibility(false);
}

void UShieldComponent::UpdateShieldValue(const float NewHealth)
{
	ShieldMaterialDynamicInstance->SetScalarParameterValue(FName("ShieldValue"), NewHealth);
	SetShieldActive(NewHealth > 1);
}

void UShieldComponent::LaunchPlayer(UPrimitiveComponent* HitComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (ACharacter* OtherCharacter = Cast<ACharacter>(OtherActor))
	{
		FVector LaunchVector = -1 * LaunchPlayerForce * Hit.ImpactNormal;
		LaunchVector = LaunchVector.RotateAngleAxis(-LaunchPlayerAngle, GetRightVector());
		OtherCharacter->LaunchCharacter(LaunchVector, true, true);
	}
}