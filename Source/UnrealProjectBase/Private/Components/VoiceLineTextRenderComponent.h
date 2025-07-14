// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/TextRenderComponent.h"
#include "Interfaces/GetSetTextable.h"
#include "VoiceLineTextRenderComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UNREALPROJECTBASE_API UVoiceLineTextRenderComponent : public UTextRenderComponent, public IGetSetTextable
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UVoiceLineTextRenderComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	virtual FText GetText_Implementation() override { return Text; }
	virtual void SetText_Implementation(const FText& NewText) override { UTextRenderComponent::SetText(NewText); }
};
