#include "CrosshairWidgetBase.h"
#include "Components/Image.h"

void UCrosshairWidgetBase::AddCrosshairProgression(float Amount)
{
	if (Amount < 0.0f) Amount = DefaultChargeAmount; // no setting the value negative
	
	CrosshairCharge = FMath::Clamp(CrosshairCharge + Amount, 0.0f, 1.0f);
	TimeSinceLastCharge = 0.0f;

	// set the visuals first
	UpdateCrosshairVisuals();

	// clear the timer so it resets based on most recent damage.
	GetWorld()->GetTimerManager().ClearTimer(DecayTimerHandle);

	// double check we have any actual charge to decay before starting the timer, otherwise dont run the timer
	if (CrosshairCharge > 0.0f)
	{
		// set a single use timer for the delay so its more consistent.
		GetWorld()->GetTimerManager().SetTimer(DecayTimerHandle, [this]()
		{
			//set the decay timer after delay
			GetWorld()->GetTimerManager().SetTimer(DecayTimerHandle,
				this, &UCrosshairWidgetBase::UpdateCrosshairDecay,
				0.016f, true); // -> end of looping timer
		}, ChargeDecayDelay, false); // dont loop this one -> closing the initial one shot timer.
	}
}

void UCrosshairWidgetBase::UpdateCrosshairDecay()
{
	if (CrosshairCharge > 0.0f)
	{
		// grab the last charge so it doesnt wipe immediately
		float LastCharge = CrosshairCharge;
		// set the interp (lerp) to go from current charge to 0.0, using decay speed to set the lerp speed. 
		CrosshairCharge = FMath::FInterpTo(CrosshairCharge, 0.0f, 0.016f, DecaySpeed); 
		if (CrosshairCharge < 0.001f || FMath::IsNearlyEqual(LastCharge, CrosshairCharge, 0.0001f))
		{
			CrosshairCharge = 0.0f;
			// Clear the timer now that we are done
			GetWorld()->GetTimerManager().ClearTimer(DecayTimerHandle);
		}
		UpdateCrosshairVisuals();
	}
	else
	{
		// Sanity check safety cleanup
		GetWorld()->GetTimerManager().ClearTimer(DecayTimerHandle);
	}
}

void UCrosshairWidgetBase::UpdateCrosshairVisuals() const
{
	if (CrosshairImage)
	{
		float Scale = FMath::Lerp(1.0f, MaxScale, CrosshairCharge);
		FLinearColor Color = FLinearColor::LerpUsingHSV(FLinearColor::White, FLinearColor::Red, CrosshairCharge);
		CrosshairImage->SetRenderScale(FVector2D(Scale, Scale));
		CrosshairImage->SetColorAndOpacity(Color);
	}
}

void UCrosshairWidgetBase::BeginDestroy()
{
	// clean up your mess you filthy animal
	if (DecayTimerHandle.IsValid() && GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(DecayTimerHandle);
	}
	Super::BeginDestroy();
}

