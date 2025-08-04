// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SubtitleConfig.generated.h"

/**
 * 
 */
UCLASS()
class UNREALPROJECTBASE_API USubtitleConfig : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly)
	bool SubtitledEnabled = true;
	UPROPERTY(EditDefaultsOnly)
	int SpokenLineQueueLength = 3;
};
