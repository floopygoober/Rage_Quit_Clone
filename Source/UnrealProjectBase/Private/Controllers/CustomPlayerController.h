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
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* DefaultMappingContext = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UCurveFloat* TutorializationTimeSlowCurve;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UCurveFloat* TutorializationCameraInterpCurve;
	
	UFUNCTION(BlueprintCallable, Category = "Input")
	void TutorialPause(
		UInputMappingContext* NewInputMappingContext,
		TSubclassOf<UUserWidget> WidgetClassToDisplay,
		AActor* DesiredLookAtActor = nullptr, UCurveFloat* TimeSlowCurve = nullptr, UCurveFloat* CameraInterpCurve = nullptr);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void EndTutorialPause(UUserWidget* WidgetToRemove);
};