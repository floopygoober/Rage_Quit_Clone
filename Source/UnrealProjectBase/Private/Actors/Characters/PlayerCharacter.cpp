// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"

#include "Actors/BaseChaosImpact.h"
#include "FMODBlueprintStatics.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Camera/CameraShakeSourceComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "Components/DecalComponent.h"
#include "Components/Hammer.h"
#include "Controllers/CustomPlayerController.h"
#include "Data/Attacks/ShockwaveAttack.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Materials/MaterialParameterCollection.h"
#include "Materials/MaterialParameterCollectionInstance.h"
#include "Microsoft/AllowMicrosoftPlatformTypes.h"
#include "UI/WidgetBlueprints/HudComponents/DirectionalDamageMask.h"
#include "UI/WidgetBlueprints/HudComponents/HealthBar.h"
#include "UI/WidgetBlueprints/HudComponents/RageBar.h"

FMOD_RESULT F_CALL HeartbeatCallback(FMOD_STUDIO_EVENT_CALLBACK_TYPE Type, FMOD_STUDIO_EVENTINSTANCE* Event, void* Parameters);

struct FFMODSelfRefData
{
	TWeakObjectPtr<APlayerCharacter> PlayerPtr;
};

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
	// setup hammer charge vfx
	// attachment set up in beginplay
	HammerChargeVFX = CreateDefaultSubobject<UNiagaraComponent>(TEXT("HammerChargeVFX"));
	HammerChargeVFX->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	HammerChargeVFX->SetAutoActivate(false);
	// setup rage ready hammer vfx
	// attachment set up in beginplay
	RageReadyVFX = CreateDefaultSubobject<UNiagaraComponent>(TEXT("RageReadyVFX"));
	RageReadyVFX->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	RageReadyVFX->SetAutoActivate(false);
	// setup windup camera shake base
	WindUpCameraShakeSource = CreateDefaultSubobject<UCameraShakeSourceComponent>(TEXT("WindUpCameraShakeSourceComponent"));
	WindUpCameraShakeSource->SetupAttachment(RootComponent);
	// setup windup camera shake base
	RageFlameSFX = CreateDefaultSubobject<UFMODAudioComponent>(TEXT("RageFlameSFX"));
	RageFlameSFX->SetAutoActivate(false);
	
	if (PlayerStats && PlayerStats->EnragedFMODEvent) RageFlameSFX->SetEvent(PlayerStats->EnragedFMODEvent);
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
	
	HammerChargeVFX->AttachToComponent(
		GetMesh(),
		FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false),
		FName(TEXT("HammerHead")));
	
	RageReadyVFX->AttachToComponent(
		GetMesh(),
		FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false),
		FName(TEXT("HammerHead")));

	RageFlameSFX->AttachToComponent(
		GetMesh(),
		FAttachmentTransformRules(EAttachmentRule::SnapToTarget, false),
		FName(TEXT("HammerHead")));

	AttackSpeed = PlayerStats->AttackSpeed;

	if (MPC_Main) MPC_MainInstance = GetWorld()->GetParameterCollectionInstance(MPC_Main);
	else UE_LOG(LogTemp, Warning, TEXT("MPC_Main not set in player!"));
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsEnraged)
	{
		AddRage(-PlayerStats->RageReductionRate * DeltaTime);
		
		if (CurrentRage <= 0.0f) EndRage();
	}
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
			DoShockwave(Hit.ImpactNormal, Hit.ImpactPoint, bIsEnraged ? PlayerStats->RageShockwaveAttackParams : PlayerStats->RegularShockwaveAttackParams);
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

void APlayerCharacter::DoShockwave(const FVector& UpDirection, const FVector& HitLocation, UShockwaveAttack* ShockwaveParams)
{
	bDoShockwaveOnLand = false;
	// set collision response of capsule to block world dynamic
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	// invalidate shockwave attack timer used for shover
	Shover->EndShover();
	// close speedlines
	// SpeedLines->DeactivateImmediate();

	// track actors to ignore
	if (!ShockwaveParams) return;
	TArray<AActor*> TrackedActorsToIgnore({this});

	if (GetMesh() && GetMesh()->GetAnimInstance())
	{
		GetMesh()->GetAnimInstance()->RequestTransitionEvent(
			FName("DoShockwaveTransition"),
			0.5f,
			ETransitionRequestQueueMode::Shared,
			ETransitionRequestOverwriteMode::Overwrite);
	}
	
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
		FFMODEventInstance ExplosionSound = UFMODBlueprintStatics::PlayEvent2D(
			GetWorld(),
			ShockwaveParams->ShockwaveSoundEvent,
			true);

		ExplosionSound.Instance->release();
	}


	// spawn huge decal
	UDecalComponent* ImpactDecal = UGameplayStatics::SpawnDecalAtLocation(
		GetWorld(),
		ShockwaveParams->ImpactDecalMaterial,
		FVector(10.0f, ShockwaveParams->InitialRadius, ShockwaveParams->InitialRadius),
		HitLocation,
		UpDirection.ToOrientationRotator(),
		10.0f);

	// rotate the decal randomly
	ImpactDecal->AddRelativeRotation(FRotator(0.0f, 0.0f, FMath::FRandRange(0.0f, 360.0f)));
}

void APlayerCharacter::QueueShockwave()
{
	bDoShockwaveOnLand = true; // check if player is grounded
}

void APlayerCharacter::LaunchForAttack(bool bLightOrHeavy)
{
	FVector LaunchVelocity;
	
	if (bLightOrHeavy)
	{
		GetCharacterMovement()->BrakingFrictionFactor = 0.0f;
		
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
	if (!PlayerHUD && InPLayerController)
	{		
		if (PlayerHUDClass) // --> UPROPERTY(EditDefaultsOnly) TSubclassOf<UPlayerHUD> HUDWidgetClass;
		{	
			PlayerHUD = CreateWidget<UPlayerHUD>(InPLayerController, PlayerHUDClass);

			if (PlayerHUD)
			{
				PlayerHUD->AddToViewport();
			}

			if (PlayerHUD->HealthProgressBar)
			{
				PlayerHUD->HealthProgressBar->InitWithHealthComp(this->HealthComponent);
			}

			if (PlayerHUD->RageProgressBar)
			{
				PlayerHUD->RageProgressBar->InitWithPlayerCharacter(this);
			}

			if (PlayerHUD->DamageMask)
			{
				PlayerHUD->DamageMask->PlayerCharacter = this;
			}
		}
	}
}

#pragma region RAGE

void APlayerCharacter::AddRage(float AddedRage)
{
	if (bHasRageBar)
	{
		// if (bIsEnraged) return;
		if (AddedRage > 0 && FMath::IsNearlyEqual(PlayerStats->MaxRage, CurrentRage)) return;
		if (AddedRage < 0 && FMath::IsNearlyEqual(0.0f, CurrentRage)) return;

		CurrentRage += AddedRage;
		CurrentRage = FMath::Clamp(CurrentRage, 0.0f, PlayerStats->MaxRage);

		if (MPC_MainInstance) MPC_MainInstance->SetScalarParameterValue("RageAmount", CurrentRage / PlayerStats->MaxRage);
		RageAdded.Broadcast();
		CheckRageFull();
	}
}

void APlayerCharacter::CheckRageFull()
{
	bIsRageFull = FMath::IsNearlyEqual(PlayerStats->MaxRage, CurrentRage);
	if (!bIsRageFull) return;
	// if (GetWorldTimerManager().IsTimerActive(HasRageTimerHandle)) return;
	if (bIsEnraged) return;
	
	OnRageFilled.Broadcast();
	
	// GetWorldTimerManager().SetTimer(
	// 	HasRageTimerHandle,
	// 	this, &APlayerCharacter::EnableRageJitter,
	// 	RageFullIndicatorFrequency,
	// 	true);

	RageReadyVFX->Activate();
	
	HeartbeatEvent = UFMODBlueprintStatics::PlayEvent2D(
		GetWorld(),
		PlayerStats->RageFilledHeartbeatEvent,
		false);
	
	HeartbeatEvent.Instance->start();
	
	FFMODSelfRefData* SelfRefData = new FFMODSelfRefData();
	SelfRefData->PlayerPtr = this;
	HeartbeatEvent.Instance->setUserData(SelfRefData);
 
	HeartbeatEvent.Instance->setCallback(HeartbeatCallback, FMOD_STUDIO_EVENT_CALLBACK_TIMELINE_MARKER | FMOD_STUDIO_EVENT_CALLBACK_DESTROYED);
}

FMOD_RESULT F_CALL HeartbeatCallback(FMOD_STUDIO_EVENT_CALLBACK_TYPE Type, FMOD_STUDIO_EVENTINSTANCE* Event, void* Parameters)
{
	switch (Type)
	{
	case FMOD_STUDIO_EVENT_CALLBACK_TIMELINE_MARKER:
		{
			FMOD::Studio::EventInstance* Instance = reinterpret_cast<FMOD::Studio::EventInstance*>(Event);
			FFMODSelfRefData* SelfRefInContext = nullptr;
			Instance->getUserData(reinterpret_cast<void**>(&SelfRefInContext));
			
			FMOD_STUDIO_TIMELINE_MARKER_PROPERTIES* Marker = static_cast<FMOD_STUDIO_TIMELINE_MARKER_PROPERTIES*>(Parameters);
			FString MarkerName = StringCast<TCHAR>(Marker->name).Get();

			if (MarkerName == "Heartbeat")
			{
				TWeakObjectPtr<APlayerCharacter> CopyPlayerPtr = SelfRefInContext->PlayerPtr;
				
				AsyncTask(ENamedThreads::Type::GameThread, [SelfRefInContext, CopyPlayerPtr]()
				{
					if (CopyPlayerPtr.IsValid())
					{
						CopyPlayerPtr->DoHeartbeat();
					}
				});
			}
			else return FMOD_ERR_DSP_NOTFOUND;

			return FMOD_OK;
			break;
		}
		
	case FMOD_STUDIO_EVENT_CALLBACK_DESTROYED:
		{
			FMOD::Studio::EventInstance* Instance = reinterpret_cast<FMOD::Studio::EventInstance*>(Event);
			FFMODSelfRefData* SelfRefInContext = nullptr;
			Instance->getUserData(reinterpret_cast<void**>(&SelfRefInContext));

			delete SelfRefInContext;
			return FMOD_OK;
			break;
		}
	}

	return FMOD_ERR_INTERNAL;
}

void APlayerCharacter::DoHeartbeat()
{
	GEngine->AddOnScreenDebugMessage(-1, 0.1f, FColor::Red, "Heartbeat");

	// FIXME: am lazy, this is listened to only by self blueprint
	RageIndicatorFadeIn.Broadcast();
	
	GetWorldTimerManager().SetTimer(
		JitterTimerHandle,
		FTimerDelegate::CreateLambda([this]()
		{
			// FIXME: am lazy, this is listened to only by self blueprint
			RageIndicatorFadeOut.Broadcast();
		}),
		RageFullIndicatorLength,
		false);
	
	UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->StartCameraShake(PlayerStats->RageFilledCameraShake);
}

void APlayerCharacter::EnableRageJitter()
{
	// // FIXME: am lazy, this is listened to only by self blueprint
	// RageIndicatorFadeIn.Broadcast();
	//
	// GetWorldTimerManager().SetTimer(
	// 	JitterTimerHandle,
	// 	FTimerDelegate::CreateLambda([this]()
	// 	{
	// 		// FIXME: am lazy, this is listened to only by self blueprint
	// 		RageIndicatorFadeOut.Broadcast();
	// 	}),
	// 	RageFullIndicatorLength,
	// 	false);
}

bool APlayerCharacter::TryDash()
{
	if (!FMath::IsNearlyEqual(CurDashCooldown, 0.0f)) return false;
	FVector InputVec = GetCharacterMovement()->GetLastInputVector();

	FVector LaunchVector = InputVec.Length() > 0.1 ? InputVec : GetActorForwardVector();
	FVector2D DashVector(LaunchVector);
	DashVector.Normalize();

	LaunchCharacter(FVector(DashVector * PlayerStats->DashVelocity, 0), false, false);
	return true;
}

void APlayerCharacter::TryUseRage()
{
	if (!bIsEnraged && FMath::IsNearlyEqual(PlayerStats->MaxRage, CurrentRage))
	{
		bIsEnraged = true;
		AttackSpeed = PlayerStats->AttackSpeed_Rage;
		GetCharacterMovement()->MaxWalkSpeed *= PlayerStats->RageMoveSpeedMult;
		HealthComponent->SetDamageReductionRate(PlayerStats->RageDamageReductionRate);
		
		UFMODBlueprintStatics::SetGlobalParameterByName(FName("RageLevel"), 1.0f);
		
		FFMODEventInstance UsedRage = UFMODBlueprintStatics::PlayEvent2D(
			GetWorld(),
			PlayerStats->RageStartedFMODEvent,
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
		RageReadyVFX->Deactivate();
		RageFlameSFX->Play();
		
		if (HeartbeatEvent.Instance)
		{
			HeartbeatEvent.Instance->stop(FMOD_STUDIO_STOP_IMMEDIATE);
			HeartbeatEvent.Instance->release();
		}

		OnRageUsed.Broadcast();
	}
}

void APlayerCharacter::EndRage()
{
	bIsEnraged = false;
	AttackSpeed = PlayerStats->AttackSpeed;
	GetCharacterMovement()->MaxWalkSpeed /= PlayerStats->RageMoveSpeedMult;
	HealthComponent->SetDamageReductionRate(0.0f);
	
	UFMODBlueprintStatics::SetGlobalParameterByName(FName("RageLevel"), 0.0f);

	RageFlameSFX->Stop();
	
	FFMODEventInstance RageEmptied = UFMODBlueprintStatics::PlayEvent2D(
			GetWorld(),
			PlayerStats->RageEndedFMODEvent,
			true);
	
	RageEmptied.Instance->release();

	if (MPC_MainInstance) MPC_MainInstance->SetScalarParameterValue("RageAmount", 0.0f);
	
	RageHammerFlamesVFX->Deactivate();
	RageIndicatorFadeOut.Broadcast();
	OnRageEmptied.Broadcast();
}

void APlayerCharacter::KillPlayer()
{
	Shover->EndShover();
	Camera->bUsePawnControlRotation = false;
	UFMODBlueprintStatics::SetGlobalParameterByName(FName("RageLevel"), 0.0f);
}

#pragma endregion
