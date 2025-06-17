// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputSubsystemInterface.h"
#include "GameFramework/PlayerController.h"
#include "CustomPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class UNREALPROJECTBASE_API ACustomPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UCurveFloat* TutorializationTimeSlowCurve;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UCurveFloat* TutorializationCameraInterpCurve;
	
	UFUNCTION(BlueprintCallable, Category = "Input")
	void TutorialPause(
		UInputMappingContext* DesiredMappingContext,
		UUserWidget* WidgetToDisplay,
		AActor* DesiredLookAtActor = nullptr,
		UCurveFloat* TimeSlowCurve = nullptr, UCurveFloat* CameraInterpCurve = nullptr);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void EndTutorialPause(UUserWidget* WidgetToRemove);
};