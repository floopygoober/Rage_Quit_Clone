// Fill out your copyright notice in the Description page of Project Settings.


#include "OnHammerNiagaraState.h"

#include "NiagaraComponent.h"
#include "Actors/Characters/PlayerCharacter.h"
#include "Components/Hammer.h"

void UOnHammerNiagaraState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                        float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (MeshComp->GetOwner())
	{
		if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(MeshComp->GetOwner()))
		{
			PlayerCharacter->GetHammer()->SwingVFXComponent->Activate(true);
		}
	}
}

void UOnHammerNiagaraState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	if (MeshComp->GetOwner())
	{
		if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(MeshComp->GetOwner()))
		{
			PlayerCharacter->GetHammer()->SwingVFXComponent->Deactivate();
		}
	}
}
