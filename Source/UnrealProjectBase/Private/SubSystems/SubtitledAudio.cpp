// Fill out your copyright notice in the Description page of Project Settings.


#include "SubtitledAudio.h"
#include "FMODAudioComponent.h"
#include "FMODBlueprintStatics.h"
#include "fmod_errors.h"
#include "NiagaraScript.h"
#include "Data/SubtitleConfig.h"
#include "Data/SubtitleTableRow.h"
#include "Interfaces/Talkable.h"
#include "Kismet/GameplayStatics.h"

struct FFMODUserData
{
	FMOD::System* CoreSystem = nullptr;
	FMOD::Studio::System* StudioSystem = nullptr;
	TWeakObjectPtr<USubtitledAudio> SubtitledAudioSystem = nullptr;
	FMOD::Sound* Sound = nullptr;
	unsigned DurationMS = 0;

	bool IsValid() const
	{
		return CoreSystem
		&& StudioSystem
		&& SubtitledAudioSystem.IsValid()
		&& Sound;
	}
};

FMOD_RESULT F_CALL StaticDialogueEventCallback(FMOD_STUDIO_EVENT_CALLBACK_TYPE Type, FMOD_STUDIO_EVENTINSTANCE* Event, void* Parameters);

USubtitledAudio::USubtitledAudio() : ActiveSubtitledAudioQueueObject()
{
	// FIXME: set path
	static ConstructorHelpers::FObjectFinder<USubtitleConfig> Config(TEXT("/Game/Game/Data/Configs/SubtitleConfig"));
	if (Config.Succeeded())
	{
		SubtitleConfig = Config.Object;
	}
}

bool USubtitledAudio::TryPlaySubtitledAudio(FSubtitledAudioQueueObject SubtitledAudioQueueObject, bool bAddsToQueue)
{
	if (!bVoiceLinesEnabled) return false;
	
	if (!SubtitledAudioQueueObject.SoundDataTable)
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "SoundDataTable invalid in SubtitledAudioQueueObject");
		return false;
	}
	if (SubtitledAudioQueueObject.LineName.IsNone())
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "LineName empty in SubtitledAudioQueueObject");
		return false;
	}
	if (!SubtitledAudioQueueObject.TargetActor.IsValid())
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "AttachmentActor is invalid in SubtitledAudioQueueObject");
		return false;
	}
	SubtitledAudioQueueObject.SpeakerComponent = Cast<USpeakerComponent>(SubtitledAudioQueueObject.TargetActor->GetComponentByClass(USpeakerComponent::StaticClass()));
	if (!SubtitledAudioQueueObject.SpeakerComponent.IsValid())
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, "SpeakerComponent is invalid in SubtitledAudioQueueObject");
		return false;
	}

	if (RecentlySpokenLines.Contains(SubtitledAudioQueueObject.LineName))
	{
		return false;
	}
	
	if (SubtitledAudioQueueObject.Priority > ActiveSubtitledAudioQueueObject.Priority)
	{
		SubtitledAudioQueue.Empty();
		CancelActiveAudioAndSubtitles();
	}

	if (!bAddsToQueue && !SubtitledAudioQueue.IsEmpty()) return false;
	
	SubtitledAudioQueue.Enqueue(SubtitledAudioQueueObject);
	PlaySubtitledAudioFromQueue();

	return true;
}

void USubtitledAudio::PlaySubtitledAudioFromQueue()
{
	if (ActiveSubtitledAudioQueueObject.IsValid()) return;
	
	FSubtitledAudioQueueObject SubtitledAudioQueueObject;
	if (!SubtitledAudioQueue.Dequeue(SubtitledAudioQueueObject)) return;
	
	// perform cursory validation
	if (SubtitledAudioQueueObject.IsValid()
		&& SubtitledAudioQueueObject.SpeakerComponent.IsValid()
		&& SubtitledAudioQueueObject.SpeakerComponent->bSpeakerActive)
	{
		ActiveSubtitledAudioQueueObject = SubtitledAudioQueueObject;

		// try get subtitle table row
		ActiveSubtitledAudioQueueObject.SubtitleTableRow = ActiveSubtitledAudioQueueObject.SoundDataTable->FindRow<FSubtitleTableRow>(ActiveSubtitledAudioQueueObject.LineName, "");
		if (!ActiveSubtitledAudioQueueObject.SubtitleTableRow || !ActiveSubtitledAudioQueueObject.SubtitleTableRow->IsValid())
		{
			UE_LOG(LogTemp, Error, TEXT("SubtitleTableRow is invalid"));
			return;
		}

		// spawn fmodaudiocomponent attached to actor
		ActiveAudioComponent = UFMODBlueprintStatics::PlayEventAttached(
			ActiveSubtitledAudioQueueObject.SubtitleTableRow->FMODEvent,
			ActiveSubtitledAudioQueueObject.SpeakerComponent.Get(),
			NAME_None,
			FVector::ZeroVector,
			EAttachLocation::Type::SnapToTarget,
			true,
			true,
			true);

		// construct & set instance metadata
		FFMODUserData* UserData = new FFMODUserData();
		UserData->StudioSystem = IFMODStudioModule::Get().GetStudioSystem(EFMODSystemContext::Runtime);
		UserData->StudioSystem->getCoreSystem(&UserData->CoreSystem);
		UserData->SubtitledAudioSystem = this;
		ActiveAudioComponent->StudioInstance->setUserData(UserData);
		
		// bind to callback
		ActiveAudioComponent->StudioInstance->setCallback(StaticDialogueEventCallback, FMOD_STUDIO_EVENT_CALLBACK_CREATE_PROGRAMMER_SOUND | FMOD_STUDIO_EVENT_CALLBACK_DESTROY_PROGRAMMER_SOUND);
		
		// set fmod key name
		ActiveAudioComponent->SetProgrammerSoundName(ActiveSubtitledAudioQueueObject.SubtitleTableRow->FMODKey);
		
		// start speakable
		if (ActiveSubtitledAudioQueueObject.SpeakerComponent.IsValid()
			&& ActiveSubtitledAudioQueueObject.SpeakerComponent->bSpeakerActive)
		{
			if (ITalkable* AsTalkable = Cast<ITalkable>(ActiveSubtitledAudioQueueObject.SpeakerComponent.Get())) AsTalkable->StartTalking();
		}

		// add to recently spoken lines queue
		RecentlySpokenLines.Enqueue(ActiveSubtitledAudioQueueObject.LineName);
	}
}

FMOD_RESULT F_CALL StaticDialogueEventCallback(FMOD_STUDIO_EVENT_CALLBACK_TYPE Type, FMOD_STUDIO_EVENTINSTANCE* Event, void* Parameters)
{
	// retrieving the instance
	FMOD::Studio::EventInstance* Instance = reinterpret_cast<FMOD::Studio::EventInstance*>(Event);

	// retrieve the user data from the instance
	FFMODUserData* Context = nullptr;
	Instance->getUserData(reinterpret_cast<void**>(&Context));

	// Switch on the current type of the callback
	switch (Type)
	{
	case FMOD_STUDIO_EVENT_CALLBACK_CREATE_PROGRAMMER_SOUND:
		{
			const FMOD_MODE SoundMode = FMOD_LOOP_NORMAL | FMOD_CREATECOMPRESSEDSAMPLE | FMOD_NONBLOCKING;
			// const FMOD_MODE SoundMode = FMOD_LOOP_NORMAL;
			
			FMOD_STUDIO_PROGRAMMER_SOUND_PROPERTIES* Props = static_cast<FMOD_STUDIO_PROGRAMMER_SOUND_PROPERTIES*>(Parameters);

			// Changing key from FString to const char*
			if (Context->SubtitledAudioSystem.IsValid())
			{
				const char* CharKey = StringCast<ANSICHAR>(*Context->SubtitledAudioSystem->GetActiveSubtitledAudioQueueObject().SubtitleTableRow->FMODKey).Get();
				
				FMOD_STUDIO_SOUND_INFO Info;
				FMOD_RESULT Result = Context->StudioSystem->getSoundInfo(CharKey, &Info);
				if (Result != FMOD_OK)
				{
					break;
				}

				FMOD::Sound* Sound = nullptr;
				Result = Context->CoreSystem->createSound(Info.name_or_data, SoundMode, &Info.exinfo, &Sound);
				if (Result == FMOD_OK)
				{
					Props->sound = reinterpret_cast<FMOD_SOUND*>(Sound);
					Props->subsoundIndex = Info.subsoundindex;
					Sound->getLength(&Context->DurationMS, FMOD_TIMEUNIT_MS);

					// defer broadcasting the setsubtitlesection delegate to the gamethread, which should be safe 
					AsyncTask(ENamedThreads::Type::GameThread, [=]()
						{
							if (Context && Context->SubtitledAudioSystem.IsValid())
							{
								Context->SubtitledAudioSystem->ActiveSubtitledAudioQueueObject.Sound = Sound;
								Context->SubtitledAudioSystem->SetSubtitleSection(0, Context);
							}
						});
				}
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("AAAHHH"));
			}

			break;
		}
	case FMOD_STUDIO_EVENT_CALLBACK_DESTROY_PROGRAMMER_SOUND:
		{
			FMOD_STUDIO_PROGRAMMER_SOUND_PROPERTIES* Props = static_cast<FMOD_STUDIO_PROGRAMMER_SOUND_PROPERTIES*>(Parameters);
			FMOD::Sound* Sound = reinterpret_cast<FMOD::Sound*>(Props->sound);
			Sound->release();
			// send this task to the game thread to cancel the active audio
			AsyncTask(ENamedThreads::Type::GameThread, [=]()
				{
					if (Context
						&& Context->SubtitledAudioSystem.IsValid()
						&& Context->SubtitledAudioSystem->ActiveSubtitledAudioQueueObject.Sound == Sound)
					{
						Context->SubtitledAudioSystem->CancelActiveAudioAndSubtitles();
						Context->SubtitledAudioSystem->PlaySubtitledAudioFromQueue();
					}

					delete Context;
				});

			break;
		}
	}
	return FMOD_OK;
}


void USubtitledAudio::SetSubtitleSection(const int SubtitleIndex, FFMODUserData* ActiveInstanceUserData)
{
	if (!ActiveSubtitledAudioQueueObject.IsValid())
	{
		return;
	}
	
	const int32 NumSubtitles = ActiveSubtitledAudioQueueObject.SubtitleTableRow->Subtitle.Num();
	const int32 NumTimings = ActiveSubtitledAudioQueueObject.SubtitleTableRow->SubtitleTiming.Num();
	
	if (NumSubtitles != NumTimings)
	{
		GEngine->AddOnScreenDebugMessage(-1,
			999.9f,
			FColor::Red,
			FString::Printf(TEXT("Number of subtitles and number of subtitle timings don't match in %s"), *ActiveSubtitledAudioQueueObject.SubtitleTableRow->FMODKey));
	
		return;
	}
	
	const float TimeForSubtitle = SubtitleIndex + 1 < NumSubtitles
		? ActiveSubtitledAudioQueueObject.SubtitleTableRow->SubtitleTiming[SubtitleIndex + 1] - ActiveSubtitledAudioQueueObject.SubtitleTableRow->SubtitleTiming[SubtitleIndex]
		: 1000.0f;

	if (bSubtitlesEnabled)
	{
		// get subtitle text
		const FText SubtitleText = FText::FromString(ActiveSubtitledAudioQueueObject.SubtitleTableRow->Subtitle[SubtitleIndex]);

		// empty safety for the conversion below
		if (SubtitleText.IsEmpty()) return;
		// display the subtitle
		FString SubtitleString = SubtitleText.ToString();
		
		SubtitlePlayed.Broadcast(SubtitleString, ActiveSubtitledAudioQueueObject);
	}

	TWeakObjectPtr WeakThis = this;
	// schedule next subtitle
	GetWorld()->GetTimerManager().SetTimer(
		SubtitleTimerHandle,
		FTimerDelegate::CreateLambda([=]()
		{
			if (WeakThis.IsValid() && WeakThis->SubtitlePlayed.IsBound())
			{
				WeakThis->SetSubtitleSection(SubtitleIndex + 1, ActiveInstanceUserData);
			}
		}),
		TimeForSubtitle,
		false
	);
}

void USubtitledAudio::CancelActiveAudioAndSubtitles()
{
	// lets WBP know to clear subtitle
	if (SubtitleStopped.IsBound()) SubtitleStopped.Broadcast();

	// cancel sound
	if (ActiveAudioComponent.IsValid())
	{
		ActiveAudioComponent->Stop();
		ActiveAudioComponent->Release();
	}
	
	// if (ActiveSubtitledAudioQueueObject.Sound) ActiveSubtitledAudioQueueObject.Sound->release();

	// disable speaker vfx
	if (ActiveSubtitledAudioQueueObject.SpeakerComponent.IsValid())
	{
		if (ITalkable* AsTalkable = Cast<ITalkable>(ActiveSubtitledAudioQueueObject.SpeakerComponent.Get())) AsTalkable->StopTalking();
	}
	
	ActiveSubtitledAudioQueueObject = FSubtitledAudioQueueObject();

	if (GetWorld()) GetWorld()->GetTimerManager().ClearTimer(SubtitleTimerHandle);
}
