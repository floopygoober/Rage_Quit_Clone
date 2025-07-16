// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetBlueprints/HudComponents/DirectionalDamageMask.h"
#include "Actors/Characters/PlayerCharacter.h"


void UDirectionalDamageMask::NativeConstruct()
{
	Super::NativeConstruct();

	if (PlayerCharacter)
	{
		PlayerCharacter->OnTakeAnyDamage.AddDynamic(this, &UDirectionalDamageMask::OnPlayerTakeDamage);
	}
}

// use the player var to calculate the damage direction from them to the instigator
void UDirectionalDamageMask::CalculateDamageDirection(AActor* DamagedActor, AController* InstigatedBy, float Damage) const
{
	if (DamagedActor && InstigatedBy)
	{
		// get both actor locations
		const FVector2D PlayerForward(DamagedActor->GetActorForwardVector());
		FVector2D PlayerToCauser2D(InstigatedBy->GetPawn()->GetActorLocation() - DamagedActor->GetActorLocation());

		PlayerToCauser2D.Normalize();

		const float Dot = PlayerToCauser2D.Dot(PlayerForward);
		// DET the angle between the players forward vector and the direction to the damage causer. 
		const float Det = PlayerToCauser2D.X * PlayerForward.Y - PlayerToCauser2D.Y * PlayerForward.X;
		const float AngleInRadians = -atan2f(Det, Dot);

		// Now we get the Direction angle in rads to display the damage decal on using the X and Y of the Material.
		ConvertToScreenSpaceDirection(AngleInRadians, Damage);
	}
}

void UDirectionalDamageMask::ConvertToScreenSpaceDirection(float AngleInRads, float Damage) const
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
	
}

void UDirectionalDamageMask::SetShaderParamValues() const
{
}

//	listens to the players health change deleagte broadcast
void UDirectionalDamageMask::OnPlayerTakeDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy,
	AActor* DamageCauser)
{
	CalculateDamageDirection(DamagedActor, InstigatedBy, Damage);
}
