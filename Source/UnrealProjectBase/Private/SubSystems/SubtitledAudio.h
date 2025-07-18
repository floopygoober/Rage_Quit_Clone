// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Fonts/SlateFontInfo.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SubtitledAudio.generated.h"

class UTextBlock;
class UFMODEvent;
class UTextRenderComponent;

/**
 * 
 */

USTRUCT(BlueprintType)
struct FSubtitledAudioQueueObject
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TObjectPtr<USoundWave> SoundWaveAsset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TWeakObjectPtr<AActor> TargetActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	FString Speaker;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TWeakObjectPtr<USceneComponent> SoundAttachmentComponent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	FSlateFontInfo SubtitleFont;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	int Priority = -1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	USoundAttenuation* SoundAttenuationSettings = nullptr;

	FSubtitledAudioQueueObject() = default;

	bool IsValid() const
	{
		return SoundWaveAsset
		&& TargetActor.IsValid();
	}

	bool operator==(const FSubtitledAudioQueueObject& Other) const
	{
		return SoundWaveAsset == Other.SoundWaveAsset
		&& Speaker == Other.Speaker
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

	
	TWeakObjectPtr<UAudioComponent> ActiveAudioComponent;
	FSubtitledAudioQueueObject ActiveSubtitledAudioQueueObject;
	TQueue<FSubtitledAudioQueueObject> SubtitledAudioQueue;
	
	FTimerHandle SubtitleTimerHandle;
};
