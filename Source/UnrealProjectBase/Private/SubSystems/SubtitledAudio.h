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

	UPROPERTY(Transient)
	TArray<TWeakObjectPtr<UAudioComponent>> AudioComponents;

	UPROPERTY(Transient)
	TArray<TWeakObjectPtr<UTextRenderComponent>> TextRendererComponents;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	int32 Priority = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subtitled Audio")
	bool bOverrides = false;
};

UCLASS()
class UNREALPROJECTBASE_API USubtitledAudio : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void EnqueueSubtitledAudio(FSubtitledAudioQueueObject SubtitledAudioQueueObject);

private:
	TQueue<FSubtitledAudioQueueObject> SubtitledAudioObjectQueue;
};
