// Fill out your copyright notice in the Description page of Project Settings.

#include "SubtitleRenderComponent.h"

USubtitleRenderComponent::USubtitleRenderComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	
	TryGetFirstTextRenderComponent();
}

bool USubtitleRenderComponent::StartTypingText(float SecondsPerLetter, FString StringToType)
{
	if (!IsValid(TRComponent))
	{
		TryGetFirstTextRenderComponent();
	}
	
	UWorld* World = GetWorld();
	if (!World) return false;

	IsCurrentlyTyping = true;

	if (TRComponent) TRComponent->SetText(FText::GetEmpty());
	
	TWeakObjectPtr WeakThis = this;
	World->GetTimerManager().SetTimer(
		TypingHandle,
		FTimerDelegate::CreateLambda([WeakThis, StringToType]()
		{
			if (WeakThis.IsValid())
			{
				if (WeakThis->CurrentLetterIndex >= StringToType.Len())
				{
					WeakThis->PauseTyping();
					WeakThis->OnTypeTextRenderEndedDelegate.Broadcast();
					return;
				}
				if (IsValid(WeakThis->TRComponent))
				{
					FString StringFromText = WeakThis->TRComponent->Text.ToString();
					StringFromText.AppendChar(StringToType[WeakThis->CurrentLetterIndex]);
					GEngine->AddOnScreenDebugMessage(1, 5.0f, FColor::White, StringFromText);
					WeakThis->TRComponent->K2_SetText(FText::FromString(StringFromText));
					++WeakThis->CurrentLetterIndex;
				}
			}
		}),
		SecondsPerLetter,
		true);
	
	return true;
}

void USubtitleRenderComponent::BeginPlay()
{
	Super::BeginPlay();
	TryGetFirstTextRenderComponent();

}

bool USubtitleRenderComponent::TryGetFirstTextRenderComponent()
{
	if (IsValid(TRComponent))
	{
		return true;
	}
	if (const AActor* Owner = GetOwner())
	{
		return IsValid(TRComponent = Owner->GetComponentByClass<UTextRenderComponent>());
	}
	return false;
}

void USubtitleRenderComponent::PauseTyping()
{
	UWorld* World = GetWorld();
	if (!World) return;
	World->GetTimerManager().PauseTimer(TypingHandle);

	IsCurrentlyTyping = false;
}

void USubtitleRenderComponent::ResumeTyping()
{
	UWorld* World = GetWorld();
	if (!World) return;
	World->GetTimerManager().UnPauseTimer(TypingHandle);

	IsCurrentlyTyping = true;
}

void USubtitleRenderComponent::EndTyping()
{
	UWorld* World = GetWorld();
	if (!World) return;
	World->GetTimerManager().ClearTimer(TypingHandle);
	
	IsCurrentlyTyping = false;
	TRComponent->SetText(FText::GetEmpty());
	CurrentLetterIndex = 0;
}
