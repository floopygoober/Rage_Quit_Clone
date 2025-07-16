// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetBlueprints/HudComponents/DirectionalDamageMask.h"
#include "Actors/Characters/PlayerCharacter.h"
#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"


void UDirectionalDamageMask::NativeConstruct()
{
	Super::NativeConstruct();

	if (!PlayerCharacter)
	{
		PlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	}

	if (PlayerCharacter != nullptr)
	{
		PlayerCharacter->OnTakeAnyDamage.AddDynamic(this, &UDirectionalDamageMask::OnPlayerTakeDamage);
	}
	
	//create the dynamic material instance in the widget if it does not exists, ensure it gets assigned before run time.
	if (!BaseMaterial)
	{
		UE_LOG(LogTemp, Warning, TEXT("BaseMaterial is not set on DirectionalDamageMask. Please set it in the Widget Blueprint."));
	}
	// if there is no mask material then create it
	if (!DamageMaskMaterial && BaseMaterial)
	{
		DamageMaskMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this, FName("DMI_MaskMaterial"));
	}

	DamageMaskImage->SetBrushFromMaterial(DamageMaskMaterial);
	DamageMaskImage->SetOpacity(CurrentMaskAlpha);
}

// use the player var to calculate the damage direction from them to the instigator
void UDirectionalDamageMask::CalculateDamageDirection(AActor* DamagedActor, AActor* Instigator)
{
	if (!IsValid(DamagedActor) || !IsValid(Instigator))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid actor(s) passed to CalculateDamageDirection."));
		return;
	}
	
	// get player location[DamagedActor] and the direction from the player to the Instigator
	FVector2D PlayerForward(-DamagedActor->GetActorForwardVector().X, DamagedActor->GetActorForwardVector().Y); 
	FVector2D PlayerToCauser2D(Instigator->GetActorLocation() - DamagedActor->GetActorLocation());	
	
	PlayerToCauser2D.Normalize();

	const float Dot = PlayerToCauser2D.Dot(PlayerForward);
	// DET the angle between the players forward vector and the direction to the damage causer. 
	const float Det = PlayerToCauser2D.X * PlayerForward.Y - PlayerToCauser2D.Y * PlayerForward.X;
	const float AngleInRadians = -atan2f(Det, Dot);

	// Now we get the Direction angle in rads to display the damage decal on using the X and Y of the Material.
	ConvertToScreenSpaceDirection(AngleInRadians);	
}

void UDirectionalDamageMask::ConvertToScreenSpaceDirection(float AngleInRads)
{
	if (DamageMaskMaterial)
	{
		// i know this looks fucking wrong but i was having a stupid and couldnt get the math right to use the same param
		// either front and back was wrong or left and right was wrong.... so now both work tadaaa.
		float AdjustedAngle = AngleInRads + PI/2; // rotate it by 90 degrees
		// only use the R and G channels of this vec 4. the other 2 are not used in the shader
		FVector4 ScreenSpaceDirection;
		// Normalize the vec4 values with the math bellow to go from [0,2] to [0,1]
		ScreenSpaceDirection.X = 0.5f * (1.0f + FMath::Sin(AngleInRads)); // R Channel
		ScreenSpaceDirection.Y = 0.5f * (1.0f + FMath::Sin(AdjustedAngle)); // G Channel
		ScreenSpaceDirection.Z = 0.0f; // B Channel - unused in shader function
		ScreenSpaceDirection.W = 1.0f; // A Channel - unused in shader function

		// passes the new vec values into the vec4 param in teh Material
		DamageMaskMaterial->SetVectorParameterValue(DamageDirectionParamName, ScreenSpaceDirection);
	}
	UpdateDamageMask();
}

//	listens to the player's health change delegate broadcast
void UDirectionalDamageMask::OnPlayerTakeDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy,
	AActor* DamageCauser)
{
	DamageTaken += Damage;
	
	// Reset Values when new Damage is Taken
	CurrentMaskAlpha = 1.0f;
	CurrentMaskIntensity = FMath::Clamp(CurrentMaskIntensity + (Damage * 0.1f),
											MinMaskIntensity, MaxMaskIntensity);

	CalculateDamageDirection(DamagedActor, DamageCauser);

	// Start melting away the mask
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this,
											&UDirectionalDamageMask::UpdateDamageMask,
											TimerUpdateFrequency, true);
}

void UDirectionalDamageMask::UpdateDamageMask()
{
	// do some mathing on the decrease per update. 
	const float AlphaDecreaseRate = TimerUpdateFrequency / FadeAwayTimer;
	const float IntensityDecreaseRate = (MaxMaskIntensity - MinMaskIntensity) * (TimerUpdateFrequency / FadeAwayTimer);

	// update time
	CurrentMaskAlpha = FMath::Max(0.0f, CurrentMaskAlpha - AlphaDecreaseRate);
	DamageTaken = FMath::Max(0.0f, DamageTaken - (TimerUpdateFrequency * 100)); // alpha decrease rate is for a 0-1 val, damage taken can scale to 100.
	CurrentMaskIntensity = FMath::Clamp(CurrentMaskIntensity - IntensityDecreaseRate, MinMaskIntensity, MaxMaskIntensity);

	// update the material
	if (DamageMaskMaterial)
	{
		// find a way to set the image opacity. 
		DamageMaskMaterial->SetScalarParameterValue(DamageMaskIntensityName, CurrentMaskIntensity);
		DamageMaskImage->SetOpacity(CurrentMaskAlpha);
	}

	// kill timer when alpha is done
	if (CurrentMaskAlpha <= 0.0f)
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
	}
}