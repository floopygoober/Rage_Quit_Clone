// Fill out your copyright notice in the Description page of Project Settings.


#include "SubtitledAudio.h"
#include "FMODAudioComponent.h"
#include "FMODBlueprintStatics.h"
#include "fmod_errors.h"
#include "Data/SubtitleTableRow.h"
#include "Interfaces/Talkable.h"
#include "Kismet/GameplayStatics.h"

void USubtitledAudio::TryPlaySubtitledAudio(FSubtitledAudioQueueObject SubtitledAudioQueueObject)
{
	if (!bSubtitlesEnabled) return;
	
	if (!SubtitledAudioQueueObject.SoundDataTable)
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "SoundDataTable invalid in SubtitledAudioQueueObject");
		return;
	}
	if (!SubtitledAudioQueueObject.LineName.IsNone())
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "LineName empty in SubtitledAudioQueueObject");
		return;
	}
	if (!SubtitledAudioQueueObject.TargetActor.IsValid())
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "AttachmentActor is invalid in SubtitledAudioQueueObject");
		return;
	}
	SubtitledAudioQueueObject.SpeakerComponent = Cast<USpeakerComponent>(SubtitledAudioQueueObject.TargetActor->GetComponentByClass(USpeakerComponent::StaticClass()));
	if (!SubtitledAudioQueueObject.SpeakerComponent.IsValid())
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "SpeakerComponent is invalid in SubtitledAudioQueueObject");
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
	if (SubtitledAudioQueueObject.IsValid()
		&& SubtitledAudioQueueObject.SpeakerComponent.IsValid()
		&& SubtitledAudioQueueObject.SpeakerComponent->bCanSpeak)
	{
		ActiveSubtitledAudioQueueObject = SubtitledAudioQueueObject;

		// spawn fmodaudiocomponent attached to actor
		ActiveAudioComponent = UFMODBlueprintStatics::PlayEventAttached(
			ActiveSubtitledAudioQueueObject.Event,
			ActiveSubtitledAudioQueueObject.SpeakerComponent.Get(),
			NAME_None,
			FVector::ZeroVector,
			EAttachLocation::Type::SnapToTarget,
			true,
			false,
			true);

		// set audiocomponent programmer sound
		ActiveAudioComponent->SetProgrammerSoundName(ActiveSubtitledAudioQueueObject.LineName.ToString());
		
		// play audio component
		ActiveAudioComponent->Play();

		// start speakable
		if (ActiveSubtitledAudioQueueObject.SpeakerComponent.IsValid()
			&& ActiveSubtitledAudioQueueObject.SpeakerComponent->bCanSpeak)
		{
			if (ITalkable* AsTalkable = Cast<ITalkable>(ActiveSubtitledAudioQueueObject.SpeakerComponent.Get())) AsTalkable->StartTalking();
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
	
	const FSubtitleTableRow* SubtitleRow = SubtitledAudioQueueObject.SoundDataTable->FindRow<FSubtitleTableRow>(SubtitledAudioQueueObject.LineName, "");
	
	const int32 NumSubtitles = SubtitleRow->Subtitle.Num();
	const int32 NumTimings = SubtitleRow->SubtitleTiming.Num();
	
	if (NumSubtitles != NumTimings)
	{
		GEngine->AddOnScreenDebugMessage(-1,
			999.9f,
			FColor::Red,
			FString::Printf(TEXT("Number of subtitles and number of subtitle timings don't match in %s"), *SubtitleRow->FMODKey));
	
		return;
	}
	
	if (SubtitleIndex >= NumSubtitles)
	{
		CancelActiveAudioAndSubtitles();
		PlaySubtitledAudioFromQueue();
		return;
	}
	
	// get current and next cue times
	int LengthMs = 0;
	if (ActiveAudioComponent.IsValid() && ActiveAudioComponent->IsActive())
	{
		FMOD::Studio::EventInstance* EventInstance = ActiveAudioComponent->StudioInstance;

		if (EventInstance)
		{
			FMOD::Studio::EventDescription* EventDesc = nullptr;
			FMOD_RESULT Result = EventInstance->getDescription(&EventDesc);

			if (Result == FMOD_OK && EventDesc)
			{
				Result = EventDesc->getLength(&LengthMs);

				if (Result != FMOD_OK)
				{
					UE_LOG(LogTemp, Warning, TEXT("Failed to get event length: %s"), *FString(FMOD_ErrorString(Result)));
				}
			}
		}
	}

	const float TimeForSubtitle = SubtitleIndex + 1 < NumSubtitles
		? SubtitleRow->SubtitleTiming[SubtitleIndex + 1] - SubtitleRow->SubtitleTiming[SubtitleIndex]
		: LengthMs / 1000.0f - SubtitleRow->SubtitleTiming[SubtitleIndex];
	
	// get subtitle text
	const FText SubtitleText = FText::FromString(SubtitleRow->Subtitle[SubtitleIndex]);
	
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

	if (ActiveSubtitledAudioQueueObject.SpeakerComponent.IsValid())
	{
		if (ITalkable* AsTalkable = Cast<ITalkable>(ActiveSubtitledAudioQueueObject.SpeakerComponent.Get())) AsTalkable->StopTalking();
	}
	
	ActiveSubtitledAudioQueueObject = FSubtitledAudioQueueObject();
	
	GetWorld()->GetTimerManager().ClearTimer(SubtitleTimerHandle);
}
