// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomPlayerController.h"

#include <string>

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "Components/TimelineComponent.h"
#include "Kismet/GameplayStatics.h"

void ACustomPlayerController::BeginPlay()
{
	Super::BeginPlay();
	World = GetWorld();
	WorldSettings = World->GetWorldSettings();
	EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
}

void ACustomPlayerController::TickActor(float DeltaTime, enum ELevelTick TickType, FActorTickFunction& ThisTickFunction)
{
	Super::TickActor(DeltaTime, TickType, ThisTickFunction);
	if (bTickSlowTimeTimeline)
	{
		if (WorldSettings)
		{
			TimeSlowTimeline.TickTimeline(DeltaTime / WorldSettings->GetEffectiveTimeDilation());
		}
	}
	if (bTickLookAtActorTimeline)
	{
		if (WorldSettings)
		{
			TransformPlayerTimeline.TickTimeline(DeltaTime);
		}
	}
}

UUserWidget* ACustomPlayerController::TutorialPause(UInputMappingContext* NewInputMappingContext,
                                                    TSubclassOf<UUserWidget> WidgetClassToDisplay,
                                                    AActor* DesiredLookAtActor,
                                                    AActor* DesiredMoveToActor,
                                                    UCurveFloat* TimeSlowCurve, UCurveFloat* LookAtActorCurve)
{
	// ensure newinputmappingcontext only contains 1 inputaction
	if(!NewInputMappingContext || NewInputMappingContext->GetMappings().Num() != 1)
	{
		UE_LOG(LogTemp, Warning, TEXT("NewInputMappingContext does not have exactly 1 input action"));
		return nullptr;
	}
	
	// use default curves if none supplied
	if (!TimeSlowCurve) TimeSlowCurve = TutorializationTimeSlowCurve;
	if (!LookAtActorCurve) LookAtActorCurve = TutorializationCameraInterpCurve;

	// setup time dilation curve & 
	bTickSlowTimeTimeline = true;
	TimeSlowTimeline = FTimeline();
	TimeSlowCurveTickFunc.BindUFunction(this, FName("OnTimeSlowTimelineTick"));
	TimeSlowTimeline.AddInterpFloat(TimeSlowCurve, TimeSlowCurveTickFunc);
	TimeSlowTimeline.SetLooping(false);
	TimeSlowTimeline.SetPlayRate(1.0f);
	TimeSlowTimeline.PlayFromStart();

	// get init camera rotation, setup look at actor curve & funcs
	if (DesiredLookAtActor && DesiredMoveToActor)
	{
		// determine current and intended look angle
		GetPlayerViewPoint(InitialCameraLocation, InitialCameraRotator);
		FVector Direction = (DesiredLookAtActor->GetActorLocation() - InitialCameraLocation).GetSafeNormal();
		TargetCameraRotator = Direction.Rotation();

		// set current and intended player locations
		InitialPlayerLocation = GetPawn()->GetActorLocation();
		TargetPlayerLocation = DesiredMoveToActor->GetActorLocation();
		
		bTickLookAtActorTimeline = true;
		TransformPlayerTimeline = FTimeline();
		TransformPlayerTimelineTickFunc.BindUFunction(this, FName("OnLookAtActorTimelineTick"));
		TransformPlayerTimeline.AddInterpFloat(LookAtActorCurve, TransformPlayerTimelineTickFunc);
		TransformPlayerTimeline.SetLooping(false);
		TransformPlayerTimeline.SetPlayRate(1.0f);
		TransformPlayerTimeline.PlayFromStart();
	}
	
	// get subsystem, clear mappings
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!InputSubsystem)
	{
		UE_LOG(LogTemp, Error, TEXT("%s() No input subsystem"), __FUNCTION__);
		return nullptr;
	}
	InputSubsystem->ClearAllMappings();

	// create tutorial widget and add to viewport
	UUserWidget* WidgetToRemove = CreateWidget<UUserWidget>(this, WidgetClassToDisplay);
	WidgetToRemove->AddToViewport(0);

	// add tutorial inputmappingcontext to inputsubsystem
	InputSubsystem->AddMappingContext(NewInputMappingContext, 0);
	// bind the input mapping contexts single input action to lambda to pass widgettoremove into an endtutorialpause call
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

	return WidgetToRemove;
}

void ACustomPlayerController::EndTutorialPause(UUserWidget* WidgetToRemove)
{
	bTickSlowTimeTimeline = false;
	bTickLookAtActorTimeline = false;
	// reset time dilation
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1);
	// remove widget
	if (WidgetToRemove)
	{
		WidgetToRemove->RemoveFromParent();
	}

	// clear input mappings, set default input mapping
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (InputSubsystem)
	{
		InputSubsystem->ClearAllMappings();
		EnhancedInputComponent->ClearActionBindings();
		if (DefaultMappingContext)
        {
	        InputSubsystem->AddMappingContext(DefaultMappingContext, 0);
			OnTutorialCompleted.Broadcast();
        }
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s() No input subsystem"), __FUNCTION__);
	}
}

void ACustomPlayerController::OnTimeSlowTimelineTick(float Value)
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), Value);
}

void ACustomPlayerController::OnTransformPlayerTimelineTick(float Value)
{
	SetControlRotation(FMath::Lerp(InitialCameraRotator, TargetCameraRotator, Value));
	GetPawn()->SetActorLocation(FMath::Lerp(InitialPlayerLocation, TargetPlayerLocation, Value));
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::White, FString::SanitizeFloat(Value));
}

FRotator ACustomPlayerController::GetPlayerCameraRotation()
{
	FVector Ignored;
	FRotator CamRot;
	GetPlayerViewPoint(Ignored, CamRot);
	return CamRot;
}
