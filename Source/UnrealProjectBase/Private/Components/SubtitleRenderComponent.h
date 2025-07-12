// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Components/TextRenderComponent.h"
#include "SubtitleRenderComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTypeTextRenderEnded);

UCLASS(Blueprintable, BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UNREALPROJECTBASE_API USubtitleRenderComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USubtitleRenderComponent();

	UFUNCTION(BlueprintCallable, Category = "Typing")
	bool StartTypingText(float SecondsPerLetter, FString StringToType);
	UFUNCTION(BlueprintCallable, Category = "Typing")
	void PauseTyping();
	UFUNCTION(BlueprintCallable, Category = "Typing")
	void ResumeTyping();
	UFUNCTION(BlueprintCallable, Category = "Typing")
	void EndTyping();
	
	UFUNCTION(BlueprintPure, Category = "Typing")
	bool GetIsCurrentlyTyping() const { return IsCurrentlyTyping; }
	UPROPERTY(BlueprintAssignable, Category = "Typing")
	FOnTypeTextRenderEnded OnTypeTextRenderEndedDelegate;
	
protected:

	void BeginPlay() override;
	TObjectPtr<UTextRenderComponent> TRComponent;
	bool TryGetFirstTextRenderComponent();
	bool IsCurrentlyTyping = false;
	int CurrentLetterIndex = 0;
	FTimerHandle TypingHandle;
};
