// Fill out your copyright notice in the Description page of Project Settings.


#include "SpeakerComponent.h"


// Sets default values for this component's properties
USpeakerComponent::USpeakerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	UActorComponent::SetAutoActivate(false);
}

void USpeakerComponent::StartTalking()
{
	Activate(true);
	SetVisibility(true, false);
}

void USpeakerComponent::StopTalking()
{
	Deactivate();
	SetVisibility(false, false);
}

