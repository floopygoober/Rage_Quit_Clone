// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/Interactable.h"

void IInteractable::Interact_Implementation()
{
	if (const UObject* Obj = Cast<UObject>(this))
	{
		UE_LOG(LogTemp, Display, TEXT("Unimplemented interaction function in: %s"), *Obj->GetName());
	}
}

// Add default functionality here for any IInteractable functions that are not pure virtual.
void IInteractable::OnMouseEnter_Implementation()
{
	if (const UObject* Obj = Cast<UObject>(this))
	{
		UE_LOG(LogTemp, Display, TEXT("Unimplemented onmouseenter function in: %s"), *Obj->GetName());
	}
}

void IInteractable::OnMouseExit_Implementation()
{
	if (const UObject* Obj = Cast<UObject>(this))
	{
		UE_LOG(LogTemp, Display, TEXT("Unimplemented onmouseexit function in: %s"), *Obj->GetName());
	}
}
