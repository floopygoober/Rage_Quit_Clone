// Fill out your copyright notice in the Description page of Project Settings.


#include "ShieldComponent.h"
#include "Kismet/KismetMaterialLibrary.h"

UShieldComponent::UShieldComponent()
{
	if (ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere")); MeshAsset.Succeeded())
	{
		UStaticMeshComponent::SetStaticMesh(MeshAsset.Object);
		UStaticMeshComponent::SetCollisionProfileName(TEXT("Shield"));
	}
}

void UShieldComponent::SetShield(const bool bIsShieldUp)
{
	if (bIsShieldUp)
	{
		SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	}
	else
	{
		SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void UShieldComponent::BeginPlay()
{
	Super::BeginPlay();

	// create sphere around enemy, set radius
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

		// Create dynamic material instance
		ShieldMaterialDynamicInstance = UKismetMaterialLibrary::CreateDynamicMaterialInstance(GetWorld(), GetMaterial(0));
		if (ShieldMaterialDynamicInstance)
		{
			SetMaterial(0, ShieldMaterialDynamicInstance);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to create dynamic material instance from Material0"));
		}

		// connect to health take damage delegate
		Health->OnHealthChange.AddDynamic(this, &UShieldComponent::UpdateShieldValue);
	}
}

void UShieldComponent::UpdateShieldValue(const float NewHealth)
{
	ShieldMaterialDynamicInstance->SetScalarParameterValue(FName("ShieldValue"), NewHealth);
	SetShield(NewHealth >= 1);
}
