// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetBlueprints/HudComponents/DirectionalDamageMask.h"
#include "Actors/Characters/PlayerCharacter.h"
#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"


void UDirectionalDamageMask::NativeConstruct()
{
	Super::NativeConstruct();

	PlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

	if (PlayerCharacter != nullptr)
	{
		PlayerCharacter->OnTakeAnyDamage.AddDynamic(this, &UDirectionalDamageMask::OnPlayerTakeDamage);
	}
}

// use the player var to calculate the damage direction from them to the instigator
void UDirectionalDamageMask::CalculateDamageDirection(AActor* DamagedActor, AActor* InstigatedBy, float Damage)
{
	if (!IsValid(DamagedActor) || !IsValid(InstigatedBy))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid actor(s) passed to CalculateDamageDirection."));
		return;
	}	
	
	UE_LOG(LogTemp, Warning, TEXT("DamagedActor Location: %s"), *DamagedActor->GetActorLocation().ToString());
	UE_LOG(LogTemp, Warning, TEXT("InstigatedBy Location: %s"), *InstigatedBy->GetActorLocation().ToString());
	
	// get both actor locations
	FVector2D PlayerForward = FVector2D(DamagedActor->GetActorForwardVector().X,
	                                    DamagedActor->GetActorForwardVector().Y);

	UE_LOG(LogTemp, Warning, TEXT("PlayerForward Vector: %s"), *DamagedActor->GetActorForwardVector().ToString());
	
	FVector2D PlayerToCauser2D = FVector2D(	InstigatedBy->GetActorLocation().X - DamagedActor->GetActorLocation().X,
	                                        InstigatedBy->GetActorLocation().Y - DamagedActor->GetActorLocation().Y);

	UE_LOG(LogTemp, Warning, TEXT("PLayer to damager vector : %s"), *PlayerToCauser2D.ToString());
	
	PlayerToCauser2D.Normalize();

	const float Dot = PlayerToCauser2D.Dot(PlayerForward);
	// DET the angle between the players forward vector and the direction to the damage causer. 
	const float Det = PlayerToCauser2D.X * PlayerForward.Y - PlayerToCauser2D.Y * PlayerForward.X;
	const float AngleInRadians = -atan2f(Det, Dot);

	// Now we get the Direction angle in rads to display the damage decal on using the X and Y of the Material.
	ConvertToScreenSpaceDirection(AngleInRadians);
	
}

void UDirectionalDamageMask::ConvertToScreenSpaceDirection(float AngleInRads) const
{
	// use the angles from the damage direction to then convert it so that it lines up with the x y coords of the screen.
	// 0,0 is top left, 1,1 is bottom right. so if the angle is zero we need 0.5x and 0.0 y for example.

	// only use the R and G channels of this vec 4. the other 2 are not used in the shader
	FVector4 ScreenSpaceDirection;
	// Normalize the vec4 values with the math bellow to go from [0,2] to [0,1]
	ScreenSpaceDirection.X = 0.5f * (1.0f + FMath::Cos(AngleInRads)); // R Channel
	ScreenSpaceDirection.Y = 0.5f * (1.0f + FMath::Sin(AngleInRads)); // G Channel
	ScreenSpaceDirection.Z = 0.0f; // B Channel - unused in shader function
	ScreenSpaceDirection.W = 1.0f; // A Channel - unused in shader function

	SetShaderParamValues(ScreenSpaceDirection);
}

void UDirectionalDamageMask::SetShaderParamValues(const FVector4& DamageDirection) const
{
	if (DamageMaskMaterial)
	{
		DamageMaskMaterial->SetVectorParameterValue(DamageDirectionParamName, DamageDirection);
		DamageMaskMaterial->SetScalarParameterValue(DamageMaskIntensityName, DamageTaken);
	}
}

//	listens to the player's health change delegate broadcast
void UDirectionalDamageMask::OnPlayerTakeDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy,
	AActor* DamageCauser)
{
	CalculateDamageDirection(DamagedActor, DamageCauser, Damage);
}
