// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SpeakerComponent.h"
#include "Fonts/SlateFontInfo.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SubtitledAudio.generated.h"

class UTextBlock;
class UFMODEvent;
class UTextRenderComponent;
class UFMODAudioComponent;

/**
 * 
 */

USTRUCT(BlueprintType)
struct FSubtitledAudioQueueObject
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TObjectPtr<UDataTable> SoundDataTable;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TObjectPtr<UFMODEvent> Event;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	FName LineName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TWeakObjectPtr<AActor> TargetActor;

	TWeakObjectPtr<USpeakerComponent> SpeakerComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	FString NameOfSpeaker;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	FSlateFontInfo SubtitleFont;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	int Priority = -1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	USoundAttenuation* SoundAttenuationSettings = nullptr;

	FSubtitledAudioQueueObject() = default;

	bool IsValid() const
	{
		return SoundDataTable
		&& LineName.IsNone()
		&& TargetActor.IsValid()
		&& TargetActor->GetComponentByClass(USpeakerComponent::StaticClass());
	}

	bool operator==(const FSubtitledAudioQueueObject& Other) const
	{
		return SoundDataTable == Other.SoundDataTable
		&& LineName == Other.LineName
		&& NameOfSpeaker == Other.NameOfSpeaker
		&& TargetActor == Other.TargetActor
		&& Priority == Other.Priority;
	}
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSubtitleEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSubtitlePlayed, FString, SubtitleString, const FSubtitledAudioQueueObject&, SubtitledAudioObject);

UCLASS()
class UNREALPROJECTBASE_API USubtitledAudio : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void TryPlaySubtitledAudio(FSubtitledAudioQueueObject SubtitledAudioQueueObject);
	UFUNCTION(BlueprintCallable)
	void CancelActiveAudioAndSubtitles();

	UFUNCTION(BlueprintPure)
	FSubtitledAudioQueueObject GetActiveSubtitledAudioQueueObject() const { return ActiveSubtitledAudioQueueObject; }
	
	void PlaySubtitledAudioFromQueue();

	UPROPERTY(BlueprintAssignable, Category = "Subtitled Audio")
	FSubtitlePlayed SubtitlePlayed;
	UPROPERTY(BlueprintAssignable, Category = "Subtitled Audio")
	FSubtitleEvent SubtitleStopped;
	
private:
	void SetSubtitleSection(const FSubtitledAudioQueueObject& SubtitledAudioQueueObject, int SubtitleIndex);

	TWeakObjectPtr<UFMODAudioComponent> ActiveAudioComponent;
	FSubtitledAudioQueueObject ActiveSubtitledAudioQueueObject;
	TQueue<FSubtitledAudioQueueObject> SubtitledAudioQueue;
	
	FTimerHandle SubtitleTimerHandle;

	// FIXME: link to actual settings
	bool bSubtitlesEnabled = true;
};
