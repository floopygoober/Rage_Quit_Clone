// Fill out your copyright notice in the Description page of Project Settings.


#include "SubtitledAudio.h"

#include "Components/AudioComponent.h"
#include "Components/TextRenderComponent.h"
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
	if (!SubtitledAudioQueueObject.TargetActor->GetComponentByClass(USubtitleRenderComponent::StaticClass()))
	{
		// GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "Actor doesn't have a SubtitleRenderComponent in SubtitledAudioQueueObject");
	}

	SubtitledAudioQueueObject.SubtitleRenderComponent = Cast<USubtitleRenderComponent>(SubtitledAudioQueueObject.TargetActor->GetComponentByClass(USubtitleRenderComponent::StaticClass()));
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
		// play audio attached to actor
		ActiveAudioComponent = UGameplayStatics::SpawnSoundAttached(
			SubtitledAudioQueueObject.SoundWaveAsset.Get(),
			SubtitledAudioQueueObject.SoundAttachmentComponent.IsValid() ? SubtitledAudioQueueObject.SoundAttachmentComponent.Get() : SubtitledAudioQueueObject.TargetActor->GetRootComponent(),
			NAME_None,
			FVector::ZeroVector,
			EAttachLocation::Type::SnapToTarget,
			true,
			1,
			1,
			0,
			SubtitledAudioQueueObject.SoundAttenuationSettings);

		ActiveSubtitledAudioQueueObject = SubtitledAudioQueueObject;
		
		SetSubtitleSection(SubtitledAudioQueueObject, 0);
	}
}

void USubtitledAudio::SetSubtitleSection(const FSubtitledAudioQueueObject& SubtitledAudioQueueObject, int SubtitleIndex)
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

	if (SubtitledAudioQueueObject.SubtitleRenderComponent.IsValid())
	{
		if (SubtitledAudioQueueObject.bInstantType)
		{
			SubtitledAudioQueueObject.SubtitleRenderComponent->SetRenderText(SubtitleString);
		}
		else
		{
			const float TimePerChar = TimeForSubtitle / SubtitleString.Len();
			SubtitledAudioQueueObject.SubtitleRenderComponent->StartTypingText(TimePerChar, SubtitleString);
		}
	}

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
	if (ActiveSubtitledAudioQueueObject.SubtitleRenderComponent.IsValid())
	{
		ActiveSubtitledAudioQueueObject.SubtitleRenderComponent->EndTyping();
	}

	if (ActiveAudioComponent.IsValid())
	{
		ActiveAudioComponent->Deactivate();
		ActiveAudioComponent = nullptr;
	}
	
	ActiveSubtitledAudioQueueObject = FSubtitledAudioQueueObject();
	
	GetWorld()->GetTimerManager().ClearTimer(SubtitleTimerHandle);
}
