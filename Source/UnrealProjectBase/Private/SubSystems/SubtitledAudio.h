// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SubtitledAudio.generated.h"

DECLARE_DELEGATE(FOnSubtitledAudioFinished);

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
	TSoftObjectPtr<USoundWave> SoundWaveAsset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TWeakObjectPtr<AActor> TargetActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TArray<UTextRenderComponent*> TextRenderComponents;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	int Priority = -1;

	FSubtitledAudioQueueObject() = default;

	bool IsValid() const
	{
		return SoundWaveAsset.IsValid() && TargetActor.IsValid() && !TextRenderComponents.IsEmpty();
	}
};

UCLASS()
class UNREALPROJECTBASE_API USubtitledAudio : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void TryPlaySubtitledAudio(FSubtitledAudioQueueObject SubtitledAudioQueueObject);

private:
	void PlaySubtitledAudio(const FSubtitledAudioQueueObject& SubtitledAudioQueueObject, const FOnSubtitledAudioFinished& OnSubtitledAudioFinished);
	void SetSubtitleSection(const FSubtitledAudioQueueObject& SubtitledAudioQueueObject, int SubtitleIndex);
	void CancelActiveAudio();

	UAudioComponent* ActiveAudioComponent;
	FSubtitledAudioQueueObject ActiveSubtitledAudioQueueObject;
	
	FTimerHandle SubtitleTimerHandle;
	FOnSubtitledAudioFinished OnSubtitledAudioFinishedDelegate;
};
