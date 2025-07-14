// Fill out your copyright notice in the Description page of Project Settings.

#include "SubtitleRenderComponent.h"
#include "Components/WidgetComponent.h"
#include "SubSystems/SubtitledAudio.h"

USubtitleRenderComponent::USubtitleRenderComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool USubtitleRenderComponent::SetRenderText(FString StringToRender)
{
	if (!TRComponent) TryGetFirstTextRenderComponent();
	
	UWorld* World = GetWorld();
	if (!World) return false;
	if (!IsValidInterface(TRComponent)) return false;
	IGetSetTextable::Execute_SetText(TRComponent.GetObject(), FText::FromString(StringToRender));
	return true;
}

bool USubtitleRenderComponent::StartTypingText(float SecondsPerLetter, FString StringToType)
{
	if (!TRComponent)
	{
		TryGetFirstTextRenderComponent();
	}
	
	UWorld* World = GetWorld();
	if (!World) return false;

	IsCurrentlyTyping = true;

	if (!IsValidInterface(TRComponent)) return false;
	
	IGetSetTextable::Execute_SetText(TRComponent.GetObject(), FText::GetEmpty());
	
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
				if (IsValidInterface(WeakThis->TRComponent))
				{
					FString StringFromText = IGetSetTextable::Execute_GetText(WeakThis->TRComponent.GetObject()).ToString();
					StringFromText.AppendChar(StringToType[WeakThis->CurrentLetterIndex]);
					GEngine->AddOnScreenDebugMessage(1, 5.0f, FColor::White, StringFromText);
					IGetSetTextable::Execute_SetText(WeakThis->TRComponent.GetObject(), FText::FromString(StringFromText));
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
	if (IsValidInterface(TRComponent))
	{
		return true;
	}
	if (const AActor* Owner = GetOwner())
	{
		// get components and instanced widgets implementing interface
		// what an abomination
		TArray<TScriptInterface<IGetSetTextable>> ComponentsWithInterface;
		
		for (UActorComponent* Component : Owner->GetComponents())
		{
			if (Component)
			{
				// get components by interface
				if (Component->GetClass()->ImplementsInterface(UGetSetTextable::StaticClass()))
				{
					TScriptInterface<IGetSetTextable> InterfaceRef;
					InterfaceRef.SetObject(Component);
					InterfaceRef.SetInterface(Cast<IGetSetTextable>(Component));
					ComponentsWithInterface.Add(InterfaceRef);
				}

				// get instnace of uuserwidget by interface
				if (UWidgetComponent* WidgetComponent = Cast<UWidgetComponent>(Component))
				{
					if (UUserWidget* WidgetObject = WidgetComponent->GetWidget())
					{
						if (WidgetObject->GetClass()->ImplementsInterface(UGetSetTextable::StaticClass()))
						{
							TScriptInterface<IGetSetTextable> InterfaceRef;
                            InterfaceRef.SetObject(WidgetObject);
                            InterfaceRef.SetInterface(Cast<IGetSetTextable>(WidgetObject));
                            ComponentsWithInterface.Add(InterfaceRef);
						}
					}
				}
			}
		}
		
		if (ComponentsWithInterface.Num() > 0)
		{
			TRComponent = ComponentsWithInterface[0];
			return true;
		}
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
	
	if (IsValidInterface(TRComponent)) IGetSetTextable::Execute_SetText(TRComponent.GetObject(), FText::GetEmpty());
	IsCurrentlyTyping = false;
	CurrentLetterIndex = 0;

	GetWorld()->GetGameInstance()->GetSubsystem<USubtitledAudio>()->PlaySubtitledAudioFromQueue();
}
