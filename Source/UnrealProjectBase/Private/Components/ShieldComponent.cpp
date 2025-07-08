// Fill out your copyright notice in the Description page of Project Settings.


#include "ShieldComponent.h"

#include "FMODBlueprintStatics.h"
#include "NiagaraComponent.h"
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

		// if (UNiagaraComponent* ExistingShieldDownVFXComponent = Owner->FindComponentByClass<UNiagaraComponent>(); !ExistingShieldDownVFXComponent)
		// {
		// 	// Dynamically add UHealthComponent at runtime
		// 	if (UNiagaraComponent* NewShieldDownVFXComponent = NewObject<UNiagaraComponent>(Owner))
		// 	{
		// 		NewShieldDownVFXComponent->RegisterComponent();
		// 		Owner->AddInstanceComponent(NewShieldDownVFXComponent); // Optional: for editor/serialization visibility
		// 	}
		// }
		//
		// ShieldDownVFXComponent = Cast<UNiagaraComponent>(GetOwner()->GetComponentByClass(UNiagaraComponent::StaticClass()));
		// ShieldDownVFXComponent->SetAutoActivate(false);
		
		// Create dynamic material instance, set
		if (!ShieldMaterialDynamicInstance)
		{
			ShieldMaterialDynamicInstance = UKismetMaterialLibrary::CreateDynamicMaterialInstance(GetWorld(), GetMaterial(0));
		}
		SetMaterial(0, ShieldMaterialDynamicInstance);

		// connect to health take damage delegate
		Health->OnHealthChange.AddUniqueDynamic(this, &UShieldComponent::UpdateShieldValue);
		Health->OnReachOneSave.AddUniqueDynamic(this, &UShieldComponent::BreakShield);
		Health->OnHealthReset.AddUniqueDynamic(this, &UShieldComponent::ResetShield);
		Health->OnDeath.AddUniqueDynamic(this, &UShieldComponent::ClearShield);
	}
}

void UShieldComponent::UpdateShieldValue(const float NewHealth)
{
	ShieldMaterialDynamicInstance->SetScalarParameterValue(FName("IsFlashing"), NewHealth != Health->GetMaxHealth());
}

void UShieldComponent::BreakShield()
{
	SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetVisibility(false);

	if (ShieldBreakVFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
		GetWorld(),
		ShieldBreakVFX,
		GetComponentLocation());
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

	if (ShieldDownSound)
	{
		ShieldDownFMODComponent = UFMODBlueprintStatics::PlayEventAttached(
			ShieldDownSound,
			GetOwner()->GetRootComponent(),
			NAME_None,
			FVector::ZeroVector,
			EAttachLocation::Type::SnapToTarget,
			true,
			true,
			false);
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

	if (UWorld* World = GetWorld())
	{
		TWeakObjectPtr WeakThis = this;
		World->GetTimerManager().SetTimer(
			ShieldBreakTimerHandle,
			FTimerDelegate::CreateLambda([WeakThis]()
			{
				if (!WeakThis.IsValid() || !WeakThis->GetOwner()) return;
				
				WeakThis->Health->ResetHealth();
			}),
			ShieldDownTime,
			false);
	}
	
	OnShieldBreak.Broadcast();
}

void UShieldComponent::ResetShield()
{
	SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	SetVisibility(true);

	if (ShieldResetVFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
		GetWorld(),
		ShieldResetVFX,
		GetComponentLocation());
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

	if (ShieldDownFMODComponent.IsValid())
	{
		ShieldDownFMODComponent->DestroyComponent();
	}
	
	OnShieldReset.Broadcast();
}

void UShieldComponent::ClearShield()
{
	SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetVisibility(false);

	Health->OnHealthChange.RemoveDynamic(this, &UShieldComponent::UpdateShieldValue);
	Health->OnReachOneSave.RemoveDynamic(this, &UShieldComponent::BreakShield);
	Health->OnHealthReset.RemoveDynamic(this, &UShieldComponent::ResetShield);
	Health->OnDeath.RemoveDynamic(this, &UShieldComponent::ClearShield);

	if (ShieldDownFMODComponent.IsValid())
	{
		ShieldDownFMODComponent->DestroyComponent();
	}
	
	DestroyComponent();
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
