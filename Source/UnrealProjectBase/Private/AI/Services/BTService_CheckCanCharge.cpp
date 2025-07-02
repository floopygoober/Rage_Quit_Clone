// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_CheckCanCharge.h"

UBTService_CheckCanCharge::UBTService_CheckCanCharge(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Interval = 0.2f;
	bNotifyTick = true;
}

void UBTService_CheckCanCharge::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
}
