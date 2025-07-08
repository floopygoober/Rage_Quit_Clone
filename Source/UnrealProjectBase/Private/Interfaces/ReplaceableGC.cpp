// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/ReplaceableGC.h"

// Add default functionality here for any IReplaceable functions that are not pure virtual.
void IReplaceableGC::ReplaceGC_Implementation()
{
	if (const UObject* Obj = Cast<UObject>(this))
	{
		UE_LOG(LogTemp, Display, TEXT("Unimplemented base replace function in: %s"), *Obj->GetName());
	}
}
