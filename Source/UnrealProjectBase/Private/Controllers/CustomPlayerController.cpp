// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

void ACustomPlayerController::TutorialPause(UInputMappingContext* DesiredMappingContext, UUserWidget* WidgetToDisplay,
                                            AActor* DesiredLookAtActor, UCurveFloat* TimeSlowCurve, UCurveFloat* CameraInterpCurve)
{
	if (!TimeSlowCurve) TimeSlowCurve = TutorializationTimeSlowCurve;
	if (!CameraInterpCurve) CameraInterpCurve = TutorializationCameraInterpCurve;

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

	if (!InputSubsystem)
	{
		UE_LOG(LogTemp, Error, TEXT("%s() No input subsystem"), __FUNCTION__);
		return;
	}
	
	InputSubsystem->ClearAllMappings();
	InputSubsystem->AddMappingContext(DesiredMappingContext, 0);

	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0);
}

void ACustomPlayerController::EndTutorialPause(UUserWidget* WidgetToRemove)
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1);
	WidgetToRemove->RemoveFromParent();
}
