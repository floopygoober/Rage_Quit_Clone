// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Kismet/KismetSystemLibrary.h"
#include "PlayerStats.generated.h"

class UShockwaveAttack;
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
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Default")
    float FreezeFrameDuration = 0.1f;

    // Attack
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attack")
    float AttackSpeed = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attack")
    float AttackSpeed_Rage = 1.2f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attack")
    float LightAttackStepForce = 500.0f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attack")
    float RageLightAttackStepForce = 500.0f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attack")
    float ChargeAttackStepForce = 1000.0f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attack")
    float RageChargeAttackStepForce = 2000.0f;

	// Shockwave
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shockwave")
	UShockwaveAttack* RegularShockwaveAttackParams;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shockwave")
	UShockwaveAttack* RageShockwaveAttackParams;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shockwave")
	FVector ShockwaveOffset = FVector(50.0f, 0.0f, -60.0f);
	
    // Movement
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float MoveSpeed = 700.0f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float RageMoveSpeedMult = 1.42f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float ChargingMoveSpeedMult = 0.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float DashVelocity = 2000.0f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float DashFOVChange = 0.0f;


    // Rage
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage")
    float MaxRage = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage")
    UCurveFloat* RageDecreaseCurve = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rage")
    float RageDamageRate = 0.8f;

    // Reflection
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Reflection")
    float ReflectionTraceRadius = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Reflection")
    TEnumAsByte<EDrawDebugTrace::Type> AssistDebugType = EDrawDebugTrace::None;

    // Dash Smash Targeting
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Targeting")
    float DashTargetingUpperAngle = 10.0f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Targeting")
    float DashTargetingLowerAngle = -90.0f;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Targeting")
    float ChargeDashTargetHalfHeight = 500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Targeting")
    float ChargeDashTargetRadius = 200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Targeting")
    float LightDashTargetHalfHeight = 200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Targeting")
    float LightDashTargetRadius = 150.0f;

	// DashSmash Travelling
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Travelling")
    float DashSmashSpeed = 1500.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Travelling")
    float DashSmashShortenDist = 1.0f;

	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dash Smash Travelling")
    float DashSmashLeapHeight = 50.0f;
};
