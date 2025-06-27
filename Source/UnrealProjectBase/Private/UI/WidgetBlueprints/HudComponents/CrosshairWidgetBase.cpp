#include "CrosshairWidgetBase.h"
#include "Components/Image.h"

void UCrosshairWidgetBase::AddCrosshairProgression(float Amount)
{
	if (Amount < 0.0f) Amount = DefaultChargeAmount; // no setting the value negative
	
	CrosshairCharge = FMath::Clamp(CrosshairCharge + Amount, 0.0f, 1.0f);
	TimeSinceLastCharge = 0.0f;
}

void UCrosshairWidgetBase::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	TimeSinceLastCharge += InDeltaTime;

	// After the delay, decay the charge
	if (TimeSinceLastCharge > ChargeDecayDelay && CrosshairCharge > 0.0f)
	{
		CrosshairCharge = FMath::FInterpTo(CrosshairCharge, 0.0f, InDeltaTime, DecaySpeed);
		if (CrosshairCharge < 0.001f)
		{
			CrosshairCharge = 0.0f;
		}
	}

	// Visuals - i just wanna say i love that i can just use the linear color name instead of building structs each time. big fan.
	if (CrosshairImage)
	{
		float Scale = FMath::Lerp(1.0f, MaxScale, CrosshairCharge);
		FLinearColor Color = FLinearColor::LerpUsingHSV(FLinearColor::White, FLinearColor::Red, CrosshairCharge);
		CrosshairImage->SetRenderScale(FVector2D(Scale, Scale));
		CrosshairImage->SetColorAndOpacity(Color);
	}
}


