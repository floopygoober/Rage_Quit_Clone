// Fill out your copyright notice in the Description page of Project Settings.


#include "ShieldComponent.h"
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
	UStaticMeshComponent::SetCollisionProfileName(TEXT("Shield"));
}

void UShieldComponent::SetShield(const bool bIsShieldUp)
{
	SetCollisionEnabled(bIsShieldUp ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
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
		Health->OneSave = true;

		// Create dynamic material instance, set
		if (!ShieldMaterialDynamicInstance)
		{
			ShieldMaterialDynamicInstance = UKismetMaterialLibrary::CreateDynamicMaterialInstance(GetWorld(), GetMaterial(0));
		}
		SetMaterial(0, ShieldMaterialDynamicInstance);

		// connect to health take damage delegate
		Health->OnHealthChange.AddDynamic(this, &UShieldComponent::UpdateShieldValue);
	}
}

void UShieldComponent::UpdateShieldValue(const float NewHealth)
{
	ShieldMaterialDynamicInstance->SetScalarParameterValue(FName("ShieldValue"), NewHealth);
	SetShield(NewHealth >= 1);
}
