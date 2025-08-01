// Fill out your copyright notice in the Description page of Project Settings.


#include "ReflectionSphere.h"

#include "NiagaraFunctionLibrary.h"
#include "Actors/Characters/PlayerCharacter.h"
#include "Interfaces/Reflectable.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values for this component's properties
UReflectionSphere::UReflectionSphere()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UReflectionSphere::TryReflectActor(AActor* ReflectedActor)
{
	if (!ReflectedActor->GetClass()->ImplementsInterface(UReflectable::StaticClass())) return;
	UWorld* World = GetWorld();
	if (!World) return;

	
	if (APlayerCharacter* Player = Cast<APlayerCharacter>(GetOwner()))
	{
		// setup for sphere trace
		FHitResult HitResult;
		const FCollisionShape TraceCollisionSphere = FCollisionShape::MakeSphere(Player->PlayerStats->ReflectionTraceRadius);
		FCollisionObjectQueryParams ObjQueryParams;
		ObjQueryParams.AddObjectTypesToQuery(ECC_GameTraceChannel4);

		const UCameraComponent* Camera = Player->GetCameraComponent();

		const bool DidHit = World->SweepSingleByObjectType(
			HitResult,
			Camera->GetComponentLocation(),
			Camera->GetForwardVector() * 10000 + Camera->GetComponentLocation(),
			FQuat::Identity,
			ObjQueryParams,
			TraceCollisionSphere);

		FRotator ReflectRotation = DidHit
		? UKismetMathLibrary::FindLookAtRotation(ReflectedActor->GetActorLocation(), HitResult.GetActor()->GetActorLocation() + ParryTargetOffset)
		: UKismetMathLibrary::FindLookAtRotation(Camera->GetComponentLocation(), Camera->GetComponentLocation() + Camera->GetForwardVector());

		if (GetOwner()) IReflectable::Execute_Reflect(ReflectedActor, GetOwner(), ReflectRotation);

		// play successful parry sound
		UFMODBlueprintStatics::PlayEventAtLocation(
			GetWorld(),
			SuccessfulParrySFX,
			FTransform(ReflectedActor->GetActorLocation()),
			true);
		
		// broadcast successful parry
		OnSuccessfulReflect.Broadcast(ReflectedActor->GetActorLocation());
		
		// hit pause & vfx
		Player->GetMesh()->bPauseAnims = true;
		UGameplayStatics::SetGlobalTimeDilation(World, Player->PlayerStats->ReflectionTimeSlowFactor);
		UGameplayStatics::GetPlayerCameraManager(World, 0)->StartCameraShake(Player->PlayerStats->SuccessfulParryCameraShake);

		FTimerHandle FreezeFrameTimerHandle;
		Player->GetWorldTimerManager().SetTimer(
			FreezeFrameTimerHandle,
			FTimerDelegate::CreateLambda([this, Player]()
			{
				Player->GetMesh()->bPauseAnims = false;
			}),
			Player->PlayerStats->ReflectionFreezeFrameDuration,
			false);

		FTimerHandle SlowmoTimerHandle;
		TWeakObjectPtr WeakThis = this;
		
		Player->GetWorldTimerManager().SetTimer(
			SlowmoTimerHandle,
			FTimerDelegate::CreateLambda([WeakThis]()
			{
				if (WeakThis.IsValid())
				{
					UGameplayStatics::SetGlobalTimeDilation(WeakThis->GetWorld(), 1);
				}
			}),
			Player->PlayerStats->ReflectionTimeSlowRealtimeDuration,
			false);
	}
	else
	{
		const FRotator ReflectRotation = ReflectedActor->GetActorRotation().GetInverse();
		if (GetOwner()) IReflectable::Execute_Reflect(ReflectedActor, GetOwner(), ReflectRotation);
	}
}

