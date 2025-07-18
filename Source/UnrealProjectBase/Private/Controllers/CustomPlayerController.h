// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputSubsystemInterface.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/PlayerController.h"
#include "CustomPlayerController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTutorialCompleted);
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

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Tutorial")
	FOnTutorialCompleted OnTutorialCompleted;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Tutorial")
	bool bSubtitlesEnabled = true;
	
	UFUNCTION(BlueprintCallable, Category = "Input")
	UUserWidget* TutorialPause(
		UInputMappingContext* NewInputMappingContext,
		TSubclassOf<UUserWidget> WidgetClassToDisplay,
		AActor* DesiredLookAtActor = nullptr,
		AActor* DesiredMoveToActor = nullptr,
		UCurveFloat* TimeSlowCurve = nullptr,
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
	void OnTransformPlayerTimelineTick(float Value);

	FRotator GetPlayerCameraRotation();
	
	FTimeline TimeSlowTimeline;
	FOnTimelineFloat TimeSlowCurveTickFunc;
	FTimeline TransformPlayerTimeline;
	FOnTimelineFloat TransformPlayerTimelineTickFunc;

	FRotator InitialCameraRotator;
	FVector InitialCameraLocation;
	FRotator TargetCameraRotator;

	FVector InitialPlayerLocation;
	FVector TargetPlayerLocation;

	bool bTickSlowTimeTimeline = false;
	bool bTickLookAtActorTimeline = false;

	TObjectPtr<UWorld> World;
	TObjectPtr<AWorldSettings> WorldSettings;

	UEnhancedInputComponent* EnhancedInputComponent;
};