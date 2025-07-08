// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"

#include "Actors/BaseChaosImpact.h"
#include "FMODBlueprintStatics.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "Components/DecalComponent.h"
#include "Components/Hammer.h"
#include "Controllers/CustomPlayerController.h"
#include "Data/Attacks/ShockwaveAttack.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Microsoft/AllowMicrosoftPlatformTypes.h"

// Sets default values
APlayerCharacter::APlayerCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(RootComponent);
	GetMesh()->SetupAttachment(Camera);
	
	Shover = CreateDefaultSubobject<UShover>(TEXT("Shover"));
	Shover->SetupAttachment(Camera);
	
	// Set up reflection sphere
	ReflectionSphere = CreateDefaultSubobject<UReflectionSphere>(TEXT("Reflection Sphere"));
	ReflectionSphere->SetupAttachment(Camera);
	ReflectionSphere->SetSphereRadius(150.0f);
	ReflectionSphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ReflectionSphere->CanCharacterStepUpOn = ECB_No;
	
	// setup health component
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
	// tag so projectiles know not to destroy themselves on overlap
	ReflectionSphere->ComponentTags.Add("ReflectorCollider");
	// channel for PlayerDetection
	ReflectionSphere->SetCollisionObjectType(ECC_GameTraceChannel7);
	// setup binding component
	PlayerBindingComponent = CreateDefaultSubobject<UPlayerBindingComponent>(TEXT("PlayerBindingComponent"));
	// setup speed lines niagara component
	SpeedLines = CreateDefaultSubobject<UNiagaraComponent>(TEXT("SpeedLinesComponent"));
	SpeedLines->SetupAttachment(Camera);
	SpeedLines->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	// setup hammer rage vfx
	// attachment set up in beginplay
	RageHammerFlamesVFX = CreateDefaultSubobject<UNiagaraComponent>(TEXT("RageHammerFlamesVFX"));
	RageHammerFlamesVFX->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	RageHammerFlamesVFX->SetAutoActivate(false);
}

#pragma region CALLBACKS

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (!Camera) UE_LOG(LogTemp, Warning, TEXT("Didn't find camera on player."));
	if (!Shover) UE_LOG(LogTemp, Warning, TEXT("Didn't find shover component on player."));

	MovementComponent = Cast<UCharacterMovementComponent>(GetComponentByClass(UCharacterMovementComponent::StaticClass()));
	
	GetCapsuleComponent()->OnComponentHit.AddDynamic(this, &APlayerCharacter::OnCapsuleComponentHit);
	ReflectionSphere->OnComponentBeginOverlap.AddDynamic(this, &APlayerCharacter::OnReflectionSphereBeginOverlap);

	OnTakeAnyDamage.AddDynamic(this, &APlayerCharacter::OnTakeDamage);

	Shover->OnShoverFirstHit.AddDynamic(this, &APlayerCharacter::OnFirstShoverHit);

	RageHammerFlamesVFX->AttachToComponent(
		GetMesh(),
		FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false),
		FName(TEXT("HammerHead")));
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void APlayerCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
}

void APlayerCharacter::OnTakeDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy,
	AActor* DamageCauser)
{
	// play sfx
	FFMODEventInstance HurtEventInstance = UFMODBlueprintStatics::PlayEvent2D(
		GetWorld(),
		PlayerStats->HurtFMODEvent,
		true);
	
	HurtEventInstance.Instance->release();

	// camera shake
	APlayerCameraManager* CamManager = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);
	CamManager->StartCameraShake(PlayerStats->OnDamageCameraShake_High);
}

#pragma endregion


void APlayerCharacter::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	
}

void APlayerCharacter::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	// CurrentTargetableActors.Remove(OtherActor);
	
}

void APlayerCharacter::OnCapsuleComponentHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit)
{
	if (bDoShockwaveOnLand)
	{
		// check if collision is with ground or with front of player
		FVector2D Forward2D(GetActorForwardVector());
		Forward2D.Normalize();
		FVector2D Normal2D(Hit.Normal);
		Normal2D.Normalize();
		if (!MovementComponent->IsFalling()
			|| -1 * FVector::DownVector.Dot(Hit.Normal) > DownwardImpactThreshold
			|| -1 * Normal2D.Dot(Forward2D) > ForwardFacingImpactThreshold)
		{
			DoShockwave(Hit.Normal, Hit.Location, bIsEnraged ? PlayerStats->RageShockwaveAttackParams : PlayerStats->RegularShockwaveAttackParams);
		}
	}
}

void APlayerCharacter::OnReflectionSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ReflectionSphere->TryReflectActor(OtherActor);
}

void APlayerCharacter::OnFirstShoverHit()
{
	// camera shake
	const ACustomPlayerController* PC = Cast<ACustomPlayerController>(GetController());
	PC->PlayerCameraManager->StartCameraShake(PlayerStats->FirstHitCameraShake);

	// slow down player
	GetCharacterMovement()->Velocity *= (1 - PlayerStats->VelocitySlowOnFirstHit);
	
	if (PlayerStats->TimeStopOnFirstHit > 0)
	{
		// cache player velocity, set gravity to zero
		FVector CachedPlayerVelocity = GetVelocity();
		GetCharacterMovement()->Velocity = FVector::ZeroVector;
		GetCapsuleComponent()->SetEnableGravity(false);
		
		FTimerHandle TimeStopTimerHandle;
		GetOwner()->GetWorldTimerManager().SetTimer(
			TimeStopTimerHandle,
			FTimerDelegate::CreateLambda([this, CachedPlayerVelocity]()
			{
				if (this)
				{
					// reset velocity
					GetCharacterMovement()->Velocity = CachedPlayerVelocity;
					GetCapsuleComponent()->SetEnableGravity(true);
				}
			}),
			PlayerStats->TimeStopOnFirstHit,
			false);
	}
}

/**
 * WILL RETURN NULLPTR IF NO VALID ACTOR IS FOUND
 * @return 
 */
AActor* APlayerCharacter::GetCurrentDashSmashTarget(bool IncludeShielded)
{
	// TObjectPtr<AActor> TargetActor = nullptr;
	// float CurrentTargetDistanceSqr = 0.0f;
	//
	// for (TObjectPtr<AActor> PotentialTargetableActor : CurrentTargetableActors)
	// {
	// 	if (PotentialTargetableActor && PotentialTargetableActor->GetClass()->ImplementsInterface(UTargettableForDashSmash::StaticClass()))
	// 	{
	// 		if (!IncludeShielded)
	// 		{
	// 			UHealthComponent* HealthComponent = Cast<UHealthComponent>(PotentialTargetableActor->GetComponentByClass(UHealthComponent::StaticClass()));
	// 			if (HealthComponent && HealthComponent->GetHealth() > 1) continue;
	// 		}
	// 		
	// 		FVector PlayerToTarget = PotentialTargetableActor->GetActorLocation() -  GetActorLocation();
	// 		if (!TargetActor || PlayerToTarget.SizeSquared() < CurrentTargetDistanceSqr)
	// 		{
	// 			FVector PlayerToTargetNorm = PlayerToTarget.GetSafeNormal();
	// 			float TargetToXYPlaneAngleDeg = 90.0f - FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(PlayerToTargetNorm, FVector::UpVector)));
	// 			if (FMath::IsWithin(TargetToXYPlaneAngleDeg, PlayerStats->DashTargetingLowerAngle, PlayerStats->DashTargetingUpperAngle))
	// 			{
	// 				TargetActor = PotentialTargetableActor;
	// 				CurrentTargetDistanceSqr = FVector::DistSquared(TargetActor->GetActorLocation(), GetActorLocation());
	// 			}
	// 		}
	// 	}
	// }
	//
	// return TargetActor;

	return nullptr;
}

void APlayerCharacter::DoDashSmash(FVector TargetedActorLocation)
{
	// // basically, get the point the player should dash to, which should be a tunable amount of
	// // distance between the center of the target actor & the player
	// FVector FlatTargetActorToPlayer = GetActorLocation() - TargetedActorLocation;
	// FlatTargetActorToPlayer.Z = 0;
	// FVector FlatTargetActorToPlayerNorm = FlatTargetActorToPlayer.GetSafeNormal();
	// DashSmashStartPoint = GetActorLocation();
	// DashSmashEndPoint = TargetedActorLocation + FlatTargetActorToPlayerNorm * PlayerStats->DashSmashShortenDist;
	//
	// // checks to see if the point the player would try to dash to would place the player
	// // below world static geometry, if it does, set the point the player would dash to
	// // to the players half height above the ground
	// FHitResult FloorDetectionHitResult;
	//
	// bool HitFloor = GetWorld()->LineTraceSingleByChannel(
	// 	FloorDetectionHitResult,
	// 	DashSmashEndPoint,
	// 	DashSmashEndPoint + FVector::DownVector * GetSimpleCollisionHalfHeight(),
	// 	ECC_WorldStatic
	// );
	//
	// if (HitFloor)
	// {
	// 	DashSmashEndPoint = FloorDetectionHitResult.ImpactPoint + FVector::UpVector * GetSimpleCollisionHalfHeight();
	// }
	//
	// // calculate dash duration & set timer countdown, set timer
	// DashDuration = (DashSmashStartPoint - DashSmashEndPoint).Length() / PlayerStats->DashSmashSpeed;
	// DashTimeRemaining = DashDuration;
	//
	// GetWorldTimerManager().SetTimer(DashTimerHandle, this, &APlayerCharacter::DashSmashLerpToLocation, 0.01f, true);
}

void APlayerCharacter::DashSmashLerpToLocation()
{
	// if (DashTimeRemaining <= 0) GetWorldTimerManager().ClearTimer(DashTimerHandle);
	// else
	// {
	// 	DashTimeRemaining -= GetWorld()->DeltaTimeSeconds;
	// 	float LerpAlpha = (DashDuration - DashTimeRemaining) / DashDuration;
	//
	// 	// true lerp player towards target
	// 	SetActorLocation(UKismetMathLibrary::VLerp(DashSmashStartPoint, DashSmashEndPoint, LerpAlpha));
	// 	AddActorWorldOffset(FVector::UpVector * DashCurve->GetFloatValue(LerpAlpha) * PlayerStats->DashSmashLeapHeight);
	// 	// lerp player camera towards target
	// 	const FQuat LookAtEnemyQuat = UKismetMathLibrary::FindLookAtRotation(Camera->GetComponentLocation(), DashSmashEndPoint).Quaternion();
	// 	Camera->SetWorldRotation(FQuat::Slerp(Camera->GetComponentRotation().Quaternion(), LookAtEnemyQuat, LerpAlpha));
	// }
}

void APlayerCharacter::DoShockwave(const FVector& UpDirection, const FVector& HitLocation, UShockwaveAttack* ShockwaveParams)
{
	bDoShockwaveOnLand = false;
	//unpause animation
	GetMesh()->bPauseAnims = false;
	// reset friction to default
	GetCharacterMovement()->BrakingFrictionFactor = PlayerStats->DefaultBreakingFrictionFactor;
	// set collision response of capsule to block world dynamic
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	// invalidate shockwave attack timer used for shover
	Shover->EndShover();
	// close speedlines
	// SpeedLines->DeactivateImmediate();

	// track actors to ignore
	if (!ShockwaveParams) return;
	TArray<AActor*> TrackedActorsToIgnore({this});
	
	for (int CurrentShockwaveIndex = 0; CurrentShockwaveIndex < ShockwaveParams->ShockwaveCount; ++CurrentShockwaveIndex)
	{
		FActorSpawnParameters SpawnParameters;
		SpawnParameters.Instigator = this;
		TObjectPtr<ABaseChaosImpact> NewChaosImpact = GetWorld()->SpawnActor<ABaseChaosImpact>(
			ABaseChaosImpact::StaticClass(),
			HitLocation,
			GetActorRotation(),
			SpawnParameters);

		float ShockwaveScale = UKismetMathLibrary::Lerp(ShockwaveParams->InitialRadius, ShockwaveParams->FinalRadius,
			CurrentShockwaveIndex / UKismetMathLibrary::FMax(1, ShockwaveParams->ShockwaveCount - 1));

		TrackedActorsToIgnore.Append(NewChaosImpact->Initialize(ShockwaveParams->ShockwaveImpactParams,  TrackedActorsToIgnore, ShockwaveScale));
		NewChaosImpact->DoAllActionsWithDelay(CurrentShockwaveIndex * ShockwaveParams->StartToFinishTime / ShockwaveParams->ShockwaveCount);
	}

	if (ShockwaveParams->ShockwaveVFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			ShockwaveParams->ShockwaveVFX,
			HitLocation,
			UpDirection.ToOrientationRotator());
	}

	if (ShockwaveParams->ShockwaveSoundEvent)
	{
		FFMODEventInstance ExplosionSound = UFMODBlueprintStatics::PlayEventAtLocation(
			GetWorld(),
			ShockwaveParams->ShockwaveSoundEvent,
			GetActorTransform(),
			true);

		ExplosionSound.Instance->release();
	}

	// spawn huge decal
	UDecalComponent* ImpactDecal = UGameplayStatics::SpawnDecalAtLocation(
		GetWorld(),
		ShockwaveParams->ImpactDecalMaterial,
		FVector(ShockwaveParams->ImpactDecalSize),
		HitLocation,
		UpDirection.ToOrientationRotator(),
		10.0f);

	// rotate the decal randomly
	ImpactDecal->AddRelativeRotation(FRotator(FMath::FRandRange(0.0f, 360.0f), 5.0f, 5.0f));
	// GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, FString::Printf(TEXT("Hit impact normal: %s"), *Hit.Normal.ToString()));

	// TODO: play impact sound of hitactor
}

void APlayerCharacter::QueueShockwave()
{
	bDoShockwaveOnLand = true; // check if player is grounded
	GetMesh()->bPauseAnims = true;
}

void APlayerCharacter::LaunchForAttack(bool bLightOrHeavy)
{
	GetCharacterMovement()->BrakingFrictionFactor = 0.0f;

	FVector LaunchVelocity;
	
	if (bLightOrHeavy)
	{
		LaunchVelocity = Camera->GetForwardVector() * PlayerStats->LightAttackStepForce;
		LaunchVelocity.Z = 0;
		
		LaunchCharacter(LaunchVelocity, true, true);
		
		FTimerHandle TimerHandle;
		GetWorldTimerManager().SetTimer(
			TimerHandle,
			FTimerDelegate::CreateLambda([this]()
			{
				if (GetCharacterMovement()) GetCharacterMovement()->BrakingFrictionFactor = PlayerStats->DefaultBreakingFrictionFactor;
			}),
			0.2f,
			false);
	}
	else
	{
		GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
		
		LaunchVelocity = Camera->GetForwardVector() * PlayerStats->ChargeAttackStepForce;
		LaunchVelocity.Z *= 0.6f;
		LaunchVelocity.Z += PlayerStats->ChargeAddedZ;
		LaunchVelocity.Z -= FMath::Clamp(GetCharacterMovement()->GetLastUpdateVelocity().Z, 0.0f, 200.0f);
	
		LaunchCharacter(LaunchVelocity, true, true);

		Shover->StartShover();
		// SpeedLines->Activate();
	}
}

void APlayerCharacter::HandleDeadBot(AActor* DeadBot)
{
	if (PlayerHUD)
	{
		PlayerHUD->NotifyBotDied();
	}
}

void APlayerCharacter::CreateAndShowHUD(APlayerController* InPLayerController)
{
	if (!PlayerHUD || !InPLayerController)
	{
		// This assumes you have a TSubclassOf<UPlayerHUD> property set to your BP widget class
		// unreal needs to know this i think so it can tell how to create the hud? need to read more on this
		if (PlayerHUDClass) // --> UPROPERTY(EditDefaultsOnly) TSubclassOf<UPlayerHUD> HUDWidgetClass;
		{	
			PlayerHUD = CreateWidget<UPlayerHUD>(InPLayerController, PlayerHUDClass);

			if (PlayerHUD)
			{
				PlayerHUD->AddToViewport();
			}
		}
	}
}

#pragma region RAGE

void APlayerCharacter::AddRage(float AddedRage)
{
	// if (bIsEnraged) return;
	if (FMath::IsNearlyEqual(PlayerStats->MaxRage, CurrentRage)) return;

	CurrentRage += AddedRage;
	CurrentRage = FMath::Clamp(CurrentRage, 0.0f, PlayerStats->MaxRage);

	CheckRageFull();
}

void APlayerCharacter::CheckRageFull()
{
	bIsRageFull = FMath::IsNearlyEqual(PlayerStats->MaxRage, CurrentRage);
	if (!bIsRageFull) return;
	if (GetWorldTimerManager().IsTimerActive(HasRageTimerHandle)) return;
	if (bIsEnraged) return;
	
	OnRageFilled.Broadcast();
	GetWorldTimerManager().SetTimer(
		HasRageTimerHandle,
		this, &APlayerCharacter::EnableRageJitter,
		RageFullIndicatorFrequency,
		true);
}

void APlayerCharacter::EnableRageJitter()
{
	// FIXME: am lazy, this is listened to only by self blueprint
	RageIndicatorFadeIn.Broadcast();

	UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->StartCameraShake(PlayerStats->RageFilledCameraShake);

	GetWorldTimerManager().SetTimer(
		JitterTimerHandle,
		FTimerDelegate::CreateLambda([this]()
		{
			// FIXME: am lazy, this is listened to only by self blueprint
			RageIndicatorFadeOut.Broadcast();
		}),
		RageFullIndicatorLength,
		false);
}

void APlayerCharacter::TryUseRage()
{
	if (FMath::IsNearlyEqual(PlayerStats->MaxRage, CurrentRage))
	{
		bIsEnraged = true;
		AttackSpeed = PlayerStats->AttackSpeed_Rage;
		GetCharacterMovement()->MaxWalkSpeed *= PlayerStats->RageMoveSpeedMult;
		HealthComponent->SetDamageReductionRate(PlayerStats->RageDamageReductionRate);
		
		UFMODBlueprintStatics::SetGlobalParameterByName(FName("Rage"), 1.0f);
		FFMODEventInstance UsedRage = UFMODBlueprintStatics::PlayEvent2D(
			GetWorld(),
			PlayerStats->RageUsedFMODEvent,
			true);
		UsedRage.Instance->release();

		// set time dilation and timer for time dilation
		UGameplayStatics::SetGlobalTimeDilation(GetWorld(), PlayerStats->OnUseRageTimeSlowFactor);
		FTimerHandle OnUseRageTimeSlowHandle;
		GetWorldTimerManager().SetTimer(
		OnUseRageTimeSlowHandle,
		FTimerDelegate::CreateLambda([this]()
		{
			UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
		}),
		PlayerStats->OnUseRageTimeSlowRealtimeDuration * PlayerStats->OnUseRageTimeSlowFactor,
		false);
		
		GetWorldTimerManager().ClearTimer(JitterTimerHandle);
		GetWorldTimerManager().ClearTimer(HasRageTimerHandle);

		DoShockwave(FVector::UpVector, GetActorLocation(), PlayerStats->UseRageShockwaveParams);

		RageHammerFlamesVFX->Activate(true);

		OnRageUsed.Broadcast();
	}
}

void APlayerCharacter::EndRage()
{
	bIsEnraged = false;
	AttackSpeed = PlayerStats->AttackSpeed;
	GetCharacterMovement()->MaxWalkSpeed /= PlayerStats->RageMoveSpeedMult;
	HealthComponent->SetDamageReductionRate(0.0f);
	UFMODBlueprintStatics::SetGlobalParameterByName(FName("Rage"), 0.0f);

	FFMODEventInstance RageEmptied = UFMODBlueprintStatics::PlayEvent2D(
			GetWorld(),
			PlayerStats->RageEmptiedFMODEvent,
			true);
	RageEmptied.Instance->release();

	RageHammerFlamesVFX->Deactivate();
	RageIndicatorFadeOut.Broadcast();
	OnRageEmptied.Broadcast();
}

void APlayerCharacter::KillPlayer()
{
	Shover->EndShover();
}

#pragma endregion
