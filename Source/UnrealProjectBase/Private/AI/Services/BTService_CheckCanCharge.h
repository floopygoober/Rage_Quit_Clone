// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_CheckCanCharge.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class UNREALPROJECTBASE_API UBTService_CheckCanCharge : public UBTService
{
	GENERATED_BODY()

public:
	explicit UBTService_CheckCanCharge(const FObjectInitializer& ObjectInitializer);

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
