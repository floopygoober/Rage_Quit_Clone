// Fill out your copyright notice in the Description page of Project Settings.


#include "ShieldComponent.h"
#include "Kismet/KismetMaterialLibrary.h"

UShieldComponent::UShieldComponent()
{
	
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
	}
	else
	{
		return;
	}
	
	if (ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere")); MeshAsset.Succeeded())
	{
		SetStaticMesh(MeshAsset.Object);
		const float AdjustedRadius = ShieldRadius / 50.0f;
		const FVector AdjustedRadiusVector = FVector(AdjustedRadius, AdjustedRadius, AdjustedRadius);
		SetWorldScale3D(AdjustedRadiusVector);
	}

	Health = Cast<UHealthComponent>(GetOwner()->GetComponentByClass(UHealthComponent::StaticClass()));

	// Create dynamic material instance 
	ShieldMaterialDynamicInstance = UKismetMaterialLibrary::CreateDynamicMaterialInstance(GetWorld(), ShieldMaterialInstance);

	// set material as overlay
	SetOverlayMaterial(ShieldMaterialDynamicInstance);

	// connect to health take damage delegate
	Health->OnHealthChange.AddDynamic(this, &UShieldComponent::UpdateShieldValue);
}

void UShieldComponent::UpdateShieldValue(const float NewHealth)
{
	ShieldMaterialDynamicInstance->SetScalarParameterValue(FName("ShieldValue"), NewHealth);
}
