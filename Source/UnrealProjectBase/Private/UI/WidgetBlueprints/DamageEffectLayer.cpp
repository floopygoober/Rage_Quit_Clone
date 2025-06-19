// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageEffectLayer.h"
#include "Blueprint/WidgetLayoutLibrary.h"

FVector UDamageEffectLayer::GetScreenSpaceOfWorldEvent(AActor* Actor, const FVector& CauserLocation) const
{
	if (Actor)
	{
		const FVector2D PlayerForward(Actor->GetActorForwardVector());
		FVector2D PlayerToCauser2D(CauserLocation - Actor->GetActorLocation());

		PlayerToCauser2D.Normalize();

		const float Dot = PlayerToCauser2D.Dot(PlayerForward);
		const float Det = PlayerToCauser2D.X * PlayerForward.Y - PlayerToCauser2D.Y * PlayerForward.X;
		const float AngleDeg = -FMath::RadiansToDegrees(atan2f(Det, Dot));

		// location scaled to viewport size of the location of the damage icon
		const FVector2D RotatedDamageIconLocation = FVector2D(0.0f, -1.0f).GetRotated(AngleDeg) * UWidgetLayoutLibrary::GetViewportSize(GetWorld());

		return FVector(RotatedDamageIconLocation, AngleDeg);
	}
	
	return FVector::ZeroVector;
}
