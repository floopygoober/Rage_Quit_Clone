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
		PlayerCharacter->GetHealthComponent()->OnHealthChange.AddDynamic(this, &UDirectionalDamageMask::OnPlayerHealthBroadcasted); 
		PlayerCharacter->GetHealthComponent()->OnHeal.AddDynamic(this, &UDirectionalDamageMask::ClearDamageMask); 
		PlayerLowHealthThreshold = PlayerCharacter->GetHealthComponent()->GetLowHealthBarrier();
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
void UDirectionalDamageMask::CalculateDamageDirection(AActor* PlayerActor, AActor* Instigator)
{
	if (!IsValid(PlayerActor) || !IsValid(Instigator))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid actor(s) passed to CalculateDamageDirection."));
		return;
	}

	// FORMULA FOR ANGLE BETWEEN 2 VECTORS
	// cos(theta) = (A DOT B) / (A.Mag * B.Mag) 
	// Angle = inverse COS((A DOT B) / (A.Mag * B.Mag)) -> inverse COS(ForwardDot / BottomMagnitudeResult) = our angle. 
	
	FVector2D PlayerForward(PlayerActor->GetActorForwardVector().X, PlayerActor->GetActorForwardVector().Y);
	FVector2D PlayerRight(PlayerActor->GetActorRightVector().X, PlayerActor->GetActorRightVector().Y);

	const FVector DirectionToInstigator = PlayerActor->GetActorLocation() - Instigator->GetActorLocation();
	FVector2D DamageDirection(DirectionToInstigator.X, DirectionToInstigator.Y);

	// normalize for consistency
	PlayerForward.Normalize();
	PlayerRight.Normalize();
	DamageDirection.Normalize();

	// Get the dot result of the angle between the players forward vector and the attacker using using The players vector as our origin forward.
	float ForwardDot = FVector2D::DotProduct(PlayerForward, DamageDirection);
	float RightDot = FVector2D::DotProduct(PlayerRight, DamageDirection);

	// Using Atan2 we can get the the corect angle in every direction, we flip the Right dot so left/right shows properly on hud. 
	float AngleInRadians = FMath::Atan2(ForwardDot, -RightDot);
	
	// pass it off to be converted to screenspace coordinates. 
	ConvertToScreenSpaceDirection(AngleInRadians);	
}

void UDirectionalDamageMask::ConvertToScreenSpaceDirection(float AngleInRads)
{
	/*	 MY BEAUTIFUL DRAWING TO SHOW THE GOAL
	 *	315*			 0 / 360			45*
	 *   0,0 ------------------------------ 1,0
	 *       |							  |
	 *       |							  |
	 *       |			   ^			  |
	 *       |			player			  |  
	 *  270* |							  |	 90*
	 *       |							  |
	 *       |							  |
	 *       |							  |
	 *   0,1 ------------------------------ 1,1  
	 *   225*			  180*				135*
	 *
	 *   using this map we will have the output translated to a 4d vector using the RG channels for the material
	 *   The B A will be ignored basically, but we need this to map the direction properly.
	 *   this map will always be the same no matter what direction the player is looking
	 *   Player forward is ALWAYS ZERO / 360
	 */
	
    if (DamageMaskMaterial)
    {
        // Map the angle directly to screen space coordinates
        FVector4 ScreenSpaceDirection;
        
        // Convert angle to normalized screen space coordinates (0-1 range)
        ScreenSpaceDirection.X = 0.5f * (1.0f + FMath::Cos(AngleInRads)); // R Channel
        ScreenSpaceDirection.Y = 0.5f * (1.0f + FMath::Sin(AngleInRads)); // G Channel
        ScreenSpaceDirection.Z = 0.0f; // B Channel - unused in shader function
        ScreenSpaceDirection.W = 1.0f; // A Channel - unused in shader function
        
        DamageMaskMaterial->SetVectorParameterValue(DamageDirectionParamName, ScreenSpaceDirection);
		UpdateDamageMask();
    }
}

void UDirectionalDamageMask::UpdateDamageMask()
{
	if ( PlayerCharacter->GetHealthComponent()->GetHealth() >= PlayerLowHealthThreshold) 
	{
		MinAlpha = 0.0f;
	}
	
	// do some mathing on the decrease per update. 
	const float AlphaDecreaseRate = TimerUpdateFrequency / FadeAwayTimer;
	const float IntensityDecreaseRate = (MaxMaskIntensity - MinMaskIntensity) * (TimerUpdateFrequency / FadeAwayTimer);

	// update time
	CurrentMaskAlpha = FMath::Max(MinAlpha, CurrentMaskAlpha - AlphaDecreaseRate);
	DamageTaken = FMath::Max(0.0f, DamageTaken - (TimerUpdateFrequency * 100)); // alpha decrease rate is for a 0-1 val, damage taken can scale to 100.
	CurrentMaskIntensity = FMath::Clamp(CurrentMaskIntensity - IntensityDecreaseRate, MinMaskIntensity, MaxMaskIntensity);
	
	// update the material
	DamageMaskMaterial->SetScalarParameterValue(DamageMaskIntensityName, CurrentMaskIntensity);
	DamageMaskImage->SetOpacity(CurrentMaskAlpha);
	
	// kill timer when alpha is done
	if (CurrentMaskAlpha <= MinAlpha)
	{
		DamageMaskMaterial->SetVectorParameterValue(DamageDirectionParamName, FLinearColor(0.5f, 0.5f, 0.0f, 1.0f));
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
	}
}

void UDirectionalDamageMask::OnPlayerHealthBroadcasted(float CurrentPlayerHealth)
{
	if (CurrentPlayerHealth <= PlayerLowHealthThreshold)
	{
		// find a variable that makes sense to replace the 2 if we have time for super polish. 
		MinAlpha = (PlayerLowHealthThreshold - (CurrentPlayerHealth / 2)) / PlayerLowHealthThreshold; // turn it into the min alpha value
	} else
	{
		// turn off the min alpha change;
		MinAlpha = 0.0f;
		
		// Use the same timer setup to melt away the damage mask again. makes it less jarring.
		GetWorld()->GetTimerManager().SetTimer(TimerHandle, this,
											&UDirectionalDamageMask::UpdateDamageMask,
											TimerUpdateFrequency, true);
	}
}

void UDirectionalDamageMask::ClearDamageMask(float HealthAmount)
{
	CurrentMaskAlpha = 0.0f;
	CurrentMaskIntensity = 0.0f;
	DamageTaken = 0.0f;
	DamageMaskMaterial->SetVectorParameterValue(DamageDirectionParamName, FLinearColor(0.5f, 0.5f, 0.0f, 1.0f));
	DamageMaskImage->SetOpacity(CurrentMaskAlpha);
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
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