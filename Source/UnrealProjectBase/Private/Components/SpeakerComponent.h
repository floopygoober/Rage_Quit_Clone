// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FMODAudioComponent.h"
#include "NiagaraComponent.h"
#include "Components/SceneComponent.h"
#include "Interfaces/Talkable.h"
#include "SpeakerComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UNREALPROJECTBASE_API USpeakerComponent : public UNiagaraComponent, public ITalkable
{
	GENERATED_BODY()

public:
	USpeakerComponent();

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Default")
	bool bSpeakerActive = true;

	virtual void StartTalking() override;
	virtual void StopTalking() override;
};
