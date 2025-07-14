// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SubtitleRenderComponent.h"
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
	TSoftObjectPtr<USoundWave> SoundWaveAsset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TWeakObjectPtr<AActor> TargetActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	TArray<USubtitleRenderComponent*> SubtitleRenderComponents;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	int Priority = -1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	bool bInstantType = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	USoundAttenuation* SoundAttenuationSettings = nullptr;
	
	FSubtitledAudioQueueObject() = default;

	bool IsValid() const
	{
		return SoundWaveAsset.IsValid() && TargetActor.IsValid() && !SubtitleRenderComponents.IsEmpty();
	}

	bool operator==(const FSubtitledAudioQueueObject& other) const
	{
		return SoundWaveAsset == other.SoundWaveAsset
		&& TargetActor == other.TargetActor
		&& SubtitleRenderComponents == other.SubtitleRenderComponents
		&& Priority == other.Priority
		&& bInstantType == other.bInstantType;
	}
};

UCLASS()
class UNREALPROJECTBASE_API USubtitledAudio : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void TryPlaySubtitledAudio(FSubtitledAudioQueueObject SubtitledAudioQueueObject);
	UFUNCTION(BlueprintCallable)
	void CancelActiveAudio();
	UFUNCTION(BlueprintCallable)
	void CancelActiveAudioAndSubtitles();

	UFUNCTION(BlueprintPure)
	FSubtitledAudioQueueObject GetActiveSubtitledAudioQueueObject() const { return ActiveSubtitledAudioQueueObject; }
	
private:
	void PlaySubtitledAudio(const FSubtitledAudioQueueObject& SubtitledAudioQueueObject);
	void SetSubtitleSection(const FSubtitledAudioQueueObject& SubtitledAudioQueueObject, int SubtitleIndex);

	UAudioComponent* ActiveAudioComponent;
	FSubtitledAudioQueueObject ActiveSubtitledAudioQueueObject;
	
	FTimerHandle SubtitleTimerHandle;
};
