// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FMODBlueprintStatics.h"
#include "Camera/CameraComponent.h"
#include "Components/BindingComponents/PlayerBindingComponent.h"
#include "Components/HealthComponent.h"
#include "Components/ReflectionSphere.h"
#include "Components/Shover.h"
#include "UI/WidgetBlueprints/PlayerHUD.h"
#include "Data/PlayerStats.h"
#include "GameFramework/Character.h"
#include "PlayerCharacter.generated.h"

struct FFMODEventInstance;
class UFMODAudioComponent;
class UNiagaraComponent;
class AHammer;
class UDecalComponent;
class UCapsuleComponent;
class USphereComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRageUsed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRageFilled);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRageEmptied);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRageIndicatorFadeIn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRageIndicatorFadeOut);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRageAdded);

UCLASS()
class UNREALPROJECTBASE_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerCharacter();

	// Called when the game starts or when spawned

#pragma region GETTERS_SETTERS

public:
	UFUNCTION(BlueprintCallable, BlueprintPure)
	UCameraComponent* GetCameraComponent() const { return Camera; }
	UFUNCTION(BlueprintCallable, BlueprintPure)
	AHammer* GetHammer() const { return Hammer; };
	UFUNCTION(BlueprintCallable, BlueprintPure)
	UHealthComponent* GetHealthComponent() const { return HealthComponent; }
#pragma endregion

#pragma region VARIABLES

#pragma region COMPONENTS
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCameraComponent* Camera;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UShover* Shover;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCharacterMovementComponent* MovementComponent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UReflectionSphere* ReflectionSphere;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UHealthComponent* HealthComponent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AHammer* Hammer;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VFX")
	UNiagaraComponent* SpeedLines;
	UPROPERTY(BlueprintReadOnly)
	UPlayerBindingComponent* PlayerBindingComponent;
	UPROPERTY(BlueprintReadOnly)
	UPlayerHUD* PlayerHUD;
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "VFX")
	UNiagaraComponent* RageHammerFlamesVFX;
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "VFX")
	UNiagaraComponent* HammerChargeVFX;
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "VFX")
	UNiagaraComponent* RageReadyVFX;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VFX")
	TObjectPtr<UCameraShakeSourceComponent> WindUpCameraShakeSource;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SFX")
	TObjectPtr<UFMODAudioComponent> RageFlameSFX;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="UI")
	TSubclassOf<UPlayerHUD> PlayerHUDClass; // no idea why i need this but it gets really mad without it. i think its because unreal needs to know what type of hud im making.
#pragma endregion

#pragma region DELEGATES
public:
	UPROPERTY(BlueprintAssignable, Category = "Rage")
	FOnRageUsed OnRageUsed;
	UPROPERTY(BlueprintAssignable, Category = "Rage")
	FOnRageFilled OnRageFilled;
	UPROPERTY(BlueprintAssignable, Category = "Rage")
	FOnRageEmptied OnRageEmptied;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Rage")
	FRageIndicatorFadeIn RageIndicatorFadeIn;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Rage")
	FRageIndicatorFadeOut RageIndicatorFadeOut;
	UPROPERTY(BlueprintAssignable, Category = "Rage")
	FRageAdded RageAdded;
#pragma endregion

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UPlayerStats* PlayerStats;
	UPROPERTY(BlueprintReadWrite, Category= "Attack")
	float AttackSpeed = 1.0f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Attack", meta=(ClampMin=-0f, ClampMax=1.0f))
	float ForwardFacingImpactThreshold = 0.8f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Attack", meta=(ClampMin=0f, ClampMax=1.0f))
	float DownwardImpactThreshold = 0;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Camera Shakes")
	TSubclassOf<UCameraShakeBase> OnDamageCameraShake;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	UMaterialParameterCollection* MPC_Main;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Rage")
	float CurrentRage = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Rage")
	float CurrentRageTime = 0;
	UPROPERTY(BlueprintReadWrite, Category = "Rage")
	bool bIsEnraged;
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Rage")
	float RageFullIndicatorFrequency = 5.0f;
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Rage")
	float RageFullIndicatorLength = 0.5f;
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "Rage")
	bool bIsRageFull;
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "Rage")
	float MaxDashCooldown = 0.0f;
	UPROPERTY(BlueprintReadWrite, VisibleAnywhere, Category = "Rage")
	float CurDashCooldown = 0.0f;
	UPROPERTY(BlueprintReadWrite, VisibleAnywhere, Category = "Rage")
	bool bHasRageBar = true;

private:
	FFMODEventInstance HeartbeatEvent;
	bool bDoShockwaveOnLand = false;
	FTimerHandle HasRageTimerHandle;
	FTimerHandle JitterTimerHandle;
	TObjectPtr<UMaterialParameterCollectionInstance> MPC_MainInstance;

#pragma endregion

#pragma region CALLBACKS

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep, const
		FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);

	UFUNCTION()
	void OnTakeDamage(
		AActor* DamagedActor,
		float Damage,
		const UDamageType* DamageType,
		AController* InstigatedBy,
		AActor* DamageCauser);

	UFUNCTION()
	void OnCapsuleComponentHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);
	UFUNCTION()
	void OnReflectionSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);
	UFUNCTION()
	void OnFirstShoverHit();
	
	virtual void Landed(const FHitResult& Hit) override;

#pragma endregion

#pragma region FUNCTIONS
	UFUNCTION()
	void DoShockwave(const FVector& UpDirection, const FVector& HitLocation, UShockwaveAttack* ShockwaveParams);
	UFUNCTION()
	void EnableRageJitter();

public:
	UFUNCTION()
	void DoHeartbeat();
	UFUNCTION(BlueprintCallable)
	bool TryDash();
	UFUNCTION(BlueprintCallable)
	void QueueShockwave();
	UFUNCTION(BlueprintCallable)
	void LaunchForAttack(bool bLightOrHeavy = true);
	UFUNCTION(BlueprintCallable)
	void AddRage(float AddedRage);
	UFUNCTION(BlueprintCallable)
	void CheckRageFull();
	UFUNCTION(BlueprintCallable)
	void TryUseRage();
	UFUNCTION(BlueprintCallable)
	void EndRage();
	UFUNCTION(BlueprintCallable)
	void KillPlayer();
	UFUNCTION(BlueprintCallable)
	void HandleDeadBot(AActor* DeadBot);
	UFUNCTION(BlueprintCallable)
	void CreateAndShowHUD(APlayerController* InPLayerController);
#pragma endregion
};
