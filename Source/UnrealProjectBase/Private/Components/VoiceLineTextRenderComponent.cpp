// Fill out your copyright notice in the Description page of Project Settings.


#include "VoiceLineTextRenderComponent.h"


// Sets default values for this component's properties
UVoiceLineTextRenderComponent::UVoiceLineTextRenderComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UVoiceLineTextRenderComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

// Called every frame
void UVoiceLineTextRenderComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                                  FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}
