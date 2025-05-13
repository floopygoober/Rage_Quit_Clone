// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/UniqueHit.h"

// Add default functionality here for any IUniqueHit functions that are not pure virtual.
void IUniqueHit::UniqueHit_Implementation()
{
	if (const UObject* Obj = Cast<UObject>(this))
	{
		UE_LOG(LogTemp, Display, TEXT("Unimplemented UniqueHit function in: %s"), *Obj->GetName());
	}
}
