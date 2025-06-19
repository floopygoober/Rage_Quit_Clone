// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FMODEvent.h"
#include "Camera/CameraComponent.h"
#include "Components/HealthComponent.h"
#include "Components/Shover.h"
#include "Components/SphereComponent.h"
#include "Data/PlayerStats.h"
#include "GameFramework/Character.h"
#include "PlayerCharacter.generated.h"

class UDecalComponent;
class UCapsuleComponent;
class USphereComponent;
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRageUsed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRageFilled);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRageEmptied);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRageIndicatorFadeIn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRageIndicatorFadeOut);

UCLASS()
class UNREALPROJECTBASE_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerCharacter();

	

protected:
#pragma region COMPONENTS

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCameraComponent* Camera;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UShover* Shover;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCharacterMovementComponent* MovementComponent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USphereComponent* ReflectionSphere;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UHealthComponent* HealthComponent;
	
#pragma endregion 
	// Called when the game starts or when spawned

#pragma region VARIABLES

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UPlayerStats* PlayerStats;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
	float AttackSpeed = 1.0f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Attack", meta=(ClampMin=-0f, ClampMax=1.0f))
	float ForwardFacingImpactThreshold = 0.8f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category= "Attack", meta=(ClampMin=0f, ClampMax=1.0f))
	float DownwardImpactThreshold = 0;
	UPROPERTY(BlueprintReadWrite, Category = "Rage")
	bool bIsEnraged;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Camera Shakes")
	TSubclassOf<UCameraShakeBase> OnDamageCameraShake;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Camera Shakes")
	TSubclassOf<UCameraShakeBase> AttackCameraShake;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Rage")
	float CurrentRage = 0;
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Rage")
	float RageFullIndicatorFrequency = 5.0f;
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Rage")
	float RageFullIndicatorLength = 0.5f;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Rage")
	FOnRageUsed OnRageUsed;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Rage")
	FOnRageFilled OnRageFilled;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Rage")
	FOnRageEmptied OnRageEmptied;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Rage")
	FRageIndicatorFadeIn RageIndicatorFadeIn;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Rage")
	FRageIndicatorFadeOut RageIndicatorFadeOut;

	//public getter for the health component so it can be used in the health bar hud component.
	UFUNCTION()
	UHealthComponent* GetHealthComponent() const { return HealthComponent; }

private:
	bool bDoShockwaveOnLand = false;
	FTimerHandle DashAttackTimerHandle;
	FTimerHandle HasRageTimerHandle;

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


	virtual void Landed(const FHitResult& Hit) override;

#pragma endregion

#pragma region FUNCTIONS
	UFUNCTION(BlueprintCallable)
	AActor* GetCurrentDashSmashTarget(bool IncludeShielded = true);
	UFUNCTION(BlueprintCallable)
	void DoDashSmash(FVector TargetedActorLocation);
	UFUNCTION()
	void DashSmashLerpToLocation();
	UFUNCTION()
	void DoShockwave(const FVector& UpDirection, const FVector& HitLocation);
	UFUNCTION(BlueprintCallable)
	void QueueShockwave();
	UFUNCTION(BlueprintCallable)
	void PauseAnims() const;
	UFUNCTION(BlueprintCallable)
	void UnpauseAnims() const;
	UFUNCTION(BlueprintCallable)
	void LaunchForAttack(bool bLightOrHeavy = true);
	UFUNCTION(BlueprintCallable)
	void AddRage(float AddedRage);
	UFUNCTION(BlueprintCallable)
	void CheckRageFull();
	UFUNCTION()
	void EnableRageJitter();
	
#pragma endregion
};
