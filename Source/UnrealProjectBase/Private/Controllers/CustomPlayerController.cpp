// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

void ACustomPlayerController::TutorialPause(UInputMappingContext* NewInputMappingContext, TSubclassOf<UUserWidget> WidgetClassToDisplay,
                                            AActor* DesiredLookAtActor, UCurveFloat* TimeSlowCurve, UCurveFloat* CameraInterpCurve)
{
	// ensure newinputmappingcontext only contains 1 inputaction
	if(!NewInputMappingContext || NewInputMappingContext->GetMappings().Num() != 1)
	{
		UE_LOG(LogTemp, Warning, TEXT("NewInputMappingContext does not have exactly 1 input action"));
		return;
	}
	
	// use default curves if none supplied
	if (!TimeSlowCurve) TimeSlowCurve = TutorializationTimeSlowCurve;
	if (!CameraInterpCurve) CameraInterpCurve = TutorializationCameraInterpCurve;

	// set time dilation
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.05);
	
	// get subsystem, clear mappings
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!InputSubsystem)
	{
		UE_LOG(LogTemp, Error, TEXT("%s() No input subsystem"), __FUNCTION__);
		return;
	}
	InputSubsystem->ClearAllMappings();
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);

	// create tutorial widget and add to viewport
	UUserWidget* WidgetToRemove = CreateWidget<UUserWidget>(this, WidgetClassToDisplay);
	WidgetToRemove->AddToViewport(0);

	// add inputmappingcontext to inputsubsystem
	InputSubsystem->AddMappingContext(NewInputMappingContext, 0);
	
	// bind single input action to lambda to pass widgettoremove into an endtutorialpause call
	if (EnhancedInputComponent)
	{
		FEnhancedInputActionEventBinding& Binding = EnhancedInputComponent->BindActionInstanceLambda(
			NewInputMappingContext->GetMappings()[0].Action,
			ETriggerEvent::Triggered,
			[this, WidgetToRemove](const FInputActionInstance& Instance)
				{
					this->EndTutorialPause(WidgetToRemove);
				});
	}
}

void ACustomPlayerController::EndTutorialPause(UUserWidget* WidgetToRemove)
{
	// reset time dilation
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1);
	// remove widget
	WidgetToRemove->RemoveFromParent();

	// clear input mappings, set default input mapping
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!InputSubsystem)
	{
		UE_LOG(LogTemp, Error, TEXT("%s() No input subsystem"), __FUNCTION__);
		return;
	}
	InputSubsystem->ClearAllMappings();

	// set default mapping context
	if (DefaultMappingContext)
	{
		InputSubsystem->AddMappingContext(DefaultMappingContext, 0);
	}
}
