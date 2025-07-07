// Fill out your copyright notice in the Description page of Project Settings.


#include "SubtitledAudio.h"
#include "Components/TextRenderComponent.h"
#include "Kismet/GameplayStatics.h"

void USubtitledAudio::TryPlaySubtitledAudio(FSubtitledAudioQueueObject SubtitledAudioQueueObject)
{
	if (!SubtitledAudioQueueObject.SoundWaveAsset.IsValid())
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "SoundWaveAsset invalid in SubtitledAudioQueueObject");
		return;
	}
	if (!SubtitledAudioQueueObject.TargetActor.IsValid())
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "TargetActor invalid in SubtitledAudioQueueObject");
		return;
	}
	if (SubtitledAudioQueueObject.TextRenderComponents.IsEmpty())
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "TextRenderComponents list empty invalid in SubtitledAudioQueueObject");
		return;
	}

	// if (SubtitledAudioQueueObject.Priority > ActiveSubtitledAudioQueueObject.Priority)
	// {
	// 	PlaySubtitledAudio(SubtitledAudioQueueObject);
	// }
}

void USubtitledAudio::PlaySubtitledAudio(const FSubtitledAudioQueueObject& SubtitledAudioQueueObject, const FOnSubtitledAudioFinished& OnSubtitledAudioFinished)
{
	// perform cursory validation
	if (SubtitledAudioQueueObject.IsValid())
	{
		// play audio attached to actor
		ActiveAudioComponent = UGameplayStatics::SpawnSoundAttached(
			SubtitledAudioQueueObject.SoundWaveAsset.Get(),
			SubtitledAudioQueueObject.TargetActor->GetRootComponent(),
			NAME_None,
			FVector::ZeroVector,
			EAttachLocation::Type::SnapToTarget,
			true);

		ActiveSubtitledAudioQueueObject = SubtitledAudioQueueObject;
		OnSubtitledAudioFinishedDelegate = OnSubtitledAudioFinished;
		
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
		CancelActiveAudio();
		return;
	}

	// get current and next cue times
	const float TimeForSubtitle = SubtitleIndex + 1 < NumSubtitles
		? Subtitles[SubtitleIndex + 1].Time - Subtitles[SubtitleIndex].Time
		: SubtitledAudioQueueObject.SoundWaveAsset->GetDuration() - Subtitles[SubtitleIndex].Time;

	// get subtitle text
	const FText& SubtitleText = Subtitles[SubtitleIndex].Text;

	// display the subtitle
	for (UTextRenderComponent* TextRenderComponent : SubtitledAudioQueueObject.TextRenderComponents)
	{
		if (IsValid(TextRenderComponent))
		{
			TextRenderComponent->SetText(SubtitleText);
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

void USubtitledAudio::CancelActiveAudio()
{
	for (UTextRenderComponent* TextRenderComponent : ActiveSubtitledAudioQueueObject.TextRenderComponents)
	{
		if (IsValid(TextRenderComponent))
		{
			TextRenderComponent->SetText(FText::GetEmpty());
		}
	}
		
	ActiveAudioComponent = nullptr;
	ActiveSubtitledAudioQueueObject = FSubtitledAudioQueueObject();
	
	GetWorld()->GetTimerManager().ClearTimer(SubtitleTimerHandle);
		
	OnSubtitledAudioFinishedDelegate.ExecuteIfBound();
	OnSubtitledAudioFinishedDelegate.Unbind();
}
