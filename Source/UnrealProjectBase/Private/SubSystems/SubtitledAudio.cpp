// Fill out your copyright notice in the Description page of Project Settings.


#include "SubtitledAudio.h"
#include "Components/AudioComponent.h"
#include "Components/TextBlock.h"
#include "Interfaces/Talkable.h"
#include "Kismet/GameplayStatics.h"

void USubtitledAudio::TryPlaySubtitledAudio(FSubtitledAudioQueueObject SubtitledAudioQueueObject)
{
	if (!SubtitledAudioQueueObject.SoundWaveAsset)
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "SoundWaveAsset invalid in SubtitledAudioQueueObject");
		return;
	}
	if (!SubtitledAudioQueueObject.TargetActor.IsValid())
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "TargetActor invalid in SubtitledAudioQueueObject");
		return;
	}
	if (SubtitledAudioQueueObject.Priority > ActiveSubtitledAudioQueueObject.Priority)
	{
		SubtitledAudioQueue.Empty();
		CancelActiveAudioAndSubtitles();
	}
	
	SubtitledAudioQueue.Enqueue(SubtitledAudioQueueObject);
	PlaySubtitledAudioFromQueue();
}

void USubtitledAudio::PlaySubtitledAudioFromQueue()
{
	if (ActiveSubtitledAudioQueueObject.IsValid()) return;
	
	FSubtitledAudioQueueObject SubtitledAudioQueueObject;
	if (!SubtitledAudioQueue.Dequeue(SubtitledAudioQueueObject)) return;
	
	// perform cursory validation
	if (SubtitledAudioQueueObject.IsValid())
	{
		ActiveSubtitledAudioQueueObject = SubtitledAudioQueueObject;
		
		// play audio attached to actor
		ActiveAudioComponent = UGameplayStatics::SpawnSoundAttached(
			ActiveSubtitledAudioQueueObject.SoundWaveAsset.Get(),
			ActiveSubtitledAudioQueueObject.SoundAttachmentComponent.IsValid() ? ActiveSubtitledAudioQueueObject.SoundAttachmentComponent.Get() : ActiveSubtitledAudioQueueObject.TargetActor->GetRootComponent(),
			NAME_None,
			FVector::ZeroVector,
			EAttachLocation::Type::SnapToTarget,
			true,
			1,
			1,
			0,
			ActiveSubtitledAudioQueueObject.SoundAttenuationSettings);

		if (ActiveSubtitledAudioQueueObject.TargetActor.IsValid()
			&& ActiveSubtitledAudioQueueObject.TargetActor->Implements<UTalkable>())
		{
			ITalkable::Execute_StartTalking(ActiveSubtitledAudioQueueObject.TargetActor.Get());
		}
		SetSubtitleSection(SubtitledAudioQueueObject, 0);
	}
}

void USubtitledAudio::SetSubtitleSection(const FSubtitledAudioQueueObject& SubtitledAudioQueueObject, const int SubtitleIndex)
{
	if (!SubtitledAudioQueueObject.IsValid())
	{
		return;
	}

	const TArray<FSubtitleCue>& Subtitles = SubtitledAudioQueueObject.SoundWaveAsset->Subtitles;
	const int32 NumSubtitles = Subtitles.Num();

	if (SubtitleIndex >= NumSubtitles)
	{
		CancelActiveAudioAndSubtitles();
		return;
	}

	// get current and next cue times
	const float TimeForSubtitle = SubtitleIndex + 1 < NumSubtitles
		? Subtitles[SubtitleIndex + 1].Time - Subtitles[SubtitleIndex].Time
		: SubtitledAudioQueueObject.SoundWaveAsset->GetDuration() - Subtitles[SubtitleIndex].Time;

	// get subtitle text
	const FText& SubtitleText = Subtitles[SubtitleIndex].Text;

	// display the subtitle
	FString SubtitleString = SubtitleText.ToString();
	
	SubtitlePlayed.Broadcast(SubtitleString, SubtitledAudioQueueObject);

	// schedule next subtitle
	GetWorld()->GetTimerManager().SetTimer(
		SubtitleTimerHandle,
		FTimerDelegate::CreateLambda([=, this]()
		{
			if (IsValid(this))
			{
				SetSubtitleSection(SubtitledAudioQueueObject, SubtitleIndex + 1);
			}
		}),
		TimeForSubtitle,
		false
	);
}

void USubtitledAudio::CancelActiveAudioAndSubtitles()
{
	SubtitleStopped.Broadcast();

	if (ActiveAudioComponent.IsValid())
	{
		ActiveAudioComponent->Deactivate();
		ActiveAudioComponent = nullptr;
	}

	if (ActiveSubtitledAudioQueueObject.TargetActor.IsValid()
			&& ActiveSubtitledAudioQueueObject.TargetActor->Implements<UTalkable>())
	{
		ITalkable::Execute_StopTalking(ActiveSubtitledAudioQueueObject.TargetActor.Get());
	}
	
	ActiveSubtitledAudioQueueObject = FSubtitledAudioQueueObject();
	
	GetWorld()->GetTimerManager().ClearTimer(SubtitleTimerHandle);
}
