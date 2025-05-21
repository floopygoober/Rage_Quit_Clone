// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PlayerCharacter.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRageUsed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRageFilled);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRageEmptied);

UCLASS()
class UNREALPROJECTBASE_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Health")
	FOnRageUsed OnRageUsed;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Health")
	FOnRageFilled OnRageFilled;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Health")
	FOnRageEmptied OnRageEmptied;
};
