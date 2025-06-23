// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/Reflectable.h"

// Add default functionality here for any IReflectable functions that are not pure virtual.
void IReflectable::Reflect_Implementation(AActor* Reflector, FRotator ReflectRotation)
{
	if (const UObject* Obj = Cast<UObject>(this))
	{
		UE_LOG(LogTemp, Display, TEXT("Unimplemented Reflect function in: %s"), *Obj->GetName());
	}
}
