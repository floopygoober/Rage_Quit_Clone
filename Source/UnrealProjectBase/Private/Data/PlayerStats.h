// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Kismet/KismetSystemLibrary.h"
#include "PlayerStats.generated.h"

class UNiagaraSystem;
class UShockwaveAttack;
class UFMODEvent;
/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class UPlayerStats : public UDataAsset
{
	GENERATED_BODY()

public:
	// Default
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Default")
    float InteractableDistance = 300.0f;

	// Settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Default")
	float BaseFOV = 120.0f;
	
    // Attack
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attack")
    float AttackSpeed = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attack")
    float AttackSpeed_Rage = 1.2f;

	// Dash Smash Travelling
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Travelling")
    float LightAttackStepForce = 500.0f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Travelling")
    float ChargeAttackStepForce = 1000.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Travelling")
	float ChargeAddedZ = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Travelling")
	float TimeStopOnFirstHit = 0.05;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Travelling")
	float VelocitySlowOnFirstHit = 0.05;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Travelling")
	TSubclassOf<UCameraShakeBase> FirstHitCameraShake;

	// Shockwave
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shockwave")
	UShockwaveAttack* RegularShockwaveAttackParams;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shockwave")
	UShockwaveAttack* RageShockwaveAttackParams;

    // Movement
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float MoveSpeed = 700.0f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float RageMoveSpeedMult = 1.42f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float ChargingMoveSpeedMult = 0.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Dash")
    float DashVelocity = 2000.0f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Dash")
    float DefaultBreakingFrictionFactor = 0.8f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement|Dash")
    float FootstepIncrementDistSqr = 20000000.0f;
	
    // Rage
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage")
    float MaxRage = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage")
	float RageReductionRate = 5.0f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage")
    float RageDamageReductionRate = 0.8f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage")
	UNiagaraSystem* RageVFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage")
	float OnUseRageTimeSlowFactor = 0.5f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage")
	float OnUseRageTimeSlowRealtimeDuration = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage")
	UShockwaveAttack* UseRageShockwaveParams;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage|Feedback")
	UFMODEvent* RageEmptiedFMODEvent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage|Feedback")
	UFMODEvent* RageFilledFMODEvent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage|Feedback")
	UFMODEvent* RageStartedFMODEvent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage|Feedback")
	UFMODEvent* EnragedFMODEvent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage|Feedback")
	UFMODEvent* RageEndedFMODEvent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage|Feedback")
	TSubclassOf<UCameraShakeBase> RageFilledCameraShake;
	
    // Reflection
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Reflection")
    float ReflectionTraceRadius = 10.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Reflection")
    float ReflectionFreezeFrameDuration = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Reflection")
	float ReflectionTimeSlowFactor = 0.7;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Reflection")
	float ReflectionTimeSlowRealtimeDuration = 0.5f;

     UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Reflection")
    TEnumAsByte<EDrawDebugTrace::Type> AssistDebugType = EDrawDebugTrace::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Reflection")
	TSubclassOf<UCameraShakeBase> SuccessfulParryCameraShake = nullptr;

    // Dash Smash Targeting
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Targeting")
    float DashTargetingUpperAngle = 10.0f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Targeting")
    float DashTargetingLowerAngle = -90.0f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Targeting|Heavy")
    float ChargeDashTargetHalfHeight = 500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Targeting|Heavy")
    float ChargeDashTargetRadius = 200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Targeting|Light")
    float LightDashTargetHalfHeight = 200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Targeting|Light")
    float LightDashTargetRadius = 150.0f;

	// Feedback
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Feedback | On Damage")
	TSubclassOf<UCameraShakeBase> OnDamageCameraShake_Low = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Feedback | On Damage")
	TSubclassOf<UCameraShakeBase> OnDamageCameraShake_Medium = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Feedback | On Damage")
	TSubclassOf<UCameraShakeBase> OnDamageCameraShake_High = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Feedback | On Damage")
	UFMODEvent* RageFilledHeartbeatEvent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Feedback | On Damage")
	UFMODEvent* HurtFMODEvent;
};
