// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/RichTextBlock.h"
#include "Components/SpeakerComponent.h"
#include "Data/SubtitleConfig.h"
#include "Data/SubtitleTableRow.h"
#include "Data/TQueueLimitedLength.h"
#include "Fonts/SlateFontInfo.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SubtitledAudio.generated.h"

struct FFMODUserData;
struct FSubtitleTableRow;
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
	FName LineName;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TObjectPtr<UDataTable> SoundDataTable;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TWeakObjectPtr<AActor> TargetActor;

	TWeakObjectPtr<USpeakerComponent> SpeakerComponent;
	FSubtitleTableRow* SubtitleTableRow;
	FMOD::Sound* Sound;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	FString NameOfSpeaker;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio", meta = (RowType="/Script/UMG.RichTextStyleRow"))
	TObjectPtr<UDataTable> SubtitleFontStylesheet;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	int Priority = -1;

	FSubtitledAudioQueueObject() = default;

	bool IsValid() const
	{
		return SoundDataTable
		&& !LineName.IsNone()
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

	USubtitledAudio();

public:
	UFUNCTION(BlueprintCallable)
	bool TryPlaySubtitledAudio(FSubtitledAudioQueueObject SubtitledAudioQueueObject, bool bAddsToQueue = true);
	UFUNCTION(BlueprintCallable)
	void CancelActiveAudioAndSubtitles();

	UFUNCTION(BlueprintCallable, Category = "Subtitled Audio")
	void SetSubtitlesEnabled(const bool bEnabled) { bSubtitlesEnabled = bEnabled; }
	UFUNCTION(BlueprintPure, Category = "Subtitled Audio")
	bool GetSubtitlesEnabled() const { return bSubtitlesEnabled; }
	UFUNCTION(BlueprintCallable, Category = "Subtitled Audio")
	void SetVoiceLinesEnabled(const bool bEnabled) { bVoiceLinesEnabled = bEnabled; }
	UFUNCTION(BlueprintPure, Category = "Subtitled Audio")
	bool GetVoiceLinesEnabled() const { return bVoiceLinesEnabled; }

	UFUNCTION(BlueprintPure)
	FSubtitledAudioQueueObject GetActiveSubtitledAudioQueueObject() const { return ActiveSubtitledAudioQueueObject; }
	
	void SetSubtitleSection(int SubtitleIndex, FFMODUserData* ActiveInstanceUserData);
	void PlaySubtitledAudioFromQueue();

	UPROPERTY(BlueprintAssignable, Category = "Subtitled Audio")
	FSubtitlePlayed SubtitlePlayed;
	UPROPERTY(BlueprintAssignable, Category = "Subtitled Audio")
	FSubtitleEvent SubtitleStopped;
	
	FSubtitledAudioQueueObject ActiveSubtitledAudioQueueObject;
	
private:
	TWeakObjectPtr<UFMODAudioComponent> ActiveAudioComponent;
	TQueue<FSubtitledAudioQueueObject> SubtitledAudioQueue;
	TLimitedQueue<FName> RecentlySpokenLines{5};
	FTimerHandle SubtitleTimerHandle;
	UPROPERTY()
	TObjectPtr<USubtitleConfig> SubtitleConfig;

	// FIXME: link to actual settings
	bool bSubtitlesEnabled = true;
	bool bVoiceLinesEnabled = true;
};
