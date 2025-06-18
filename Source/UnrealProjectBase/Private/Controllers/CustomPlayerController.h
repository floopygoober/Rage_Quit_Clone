// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputSubsystemInterface.h"
#include "Components/TimelineComponent.h"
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
	UUserWidget* TutorialPause(
		UInputMappingContext* NewInputMappingContext,
		TSubclassOf<UUserWidget> WidgetClassToDisplay,
		AActor* DesiredLookAtActor = nullptr, UCurveFloat* TimeSlowCurve = nullptr,
		UCurveFloat* LookAtActorCurve = nullptr);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void EndTutorialPause(UUserWidget* WidgetToRemove);

protected:
	void TickActor(float DeltaTime, enum ELevelTick TickType, FActorTickFunction& ThisTickFunction) override;

	virtual void BeginPlay() override;
private:
	UFUNCTION()
	void OnTimeSlowTimelineTick(float Value);
	
	UFUNCTION()
	void OnLookAtActorTimelineTick(float Value);

	FRotator GetPlayerCameraRotation();
	
	FTimeline TimeSlowTimeline;
	FOnTimelineFloat TimeSlowCurveTickFunc;
	FTimeline LookAtActorTimeline;
	FOnTimelineFloat LookAtActorTimelineTickFunc;

	FRotator InitialCameraRotator;
	FVector InitialCameraLocation;
	FRotator TargetCameraRotator;

	bool bTickSlowTimeTimeline = false;
	bool bTickLookAtActorTimeline = false;

	TObjectPtr<UWorld> World;
	TObjectPtr<AWorldSettings> WorldSettings;
};