// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SubtitledAudio.generated.h"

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
	TWeakObjectPtr<USoundWave> SoundWaveAsset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TSoftObjectPtr<AActor> TargetActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TArray<TSoftObjectPtr<UTextRenderComponent>> TextRenderComponents;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	int32 Priority = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	bool bOverrides = false;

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
	void EnqueueSubtitledAudio(FSubtitledAudioQueueObject SubtitledAudioQueueObject);
	UFUNCTION(BlueprintCallable)
	void PlaySubtitledAudio(const FSubtitledAudioQueueObject& SubtitledAudioQueueObject);

private:
	TQueue<FSubtitledAudioQueueObject> SubtitledAudioObjectQueue;

	UFUNCTION()
	void SetSubtitleSection(const FSubtitledAudioQueueObject& SubtitledAudioQueueObject, int SubtitleIndex);

	FTimerHandle SubtitleTimerHandle;
};
