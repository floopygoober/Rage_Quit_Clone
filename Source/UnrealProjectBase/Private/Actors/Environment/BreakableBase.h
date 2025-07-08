// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FMODEvent.h"
#include "GeometryCollection/GeometryCollectionActor.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Interfaces/ReplaceableGC.h"
#include "BreakableBase.generated.h"

class UNiagaraSystem;
class UGeometryCollection;
class UNavModifierComponent;

UCLASS()
class UNREALPROJECTBASE_API ABreakableBase : public AGeometryCollectionActor, public IReplaceableGC
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABreakableBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Mesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UGeometryCollectionComponent* GC;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UNavModifierComponent* NavModifier;

	UFUNCTION(Blueprintable, BlueprintCallable)
	virtual void OnFirstBreak();

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	UGeometryCollection* RestCollection;
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	UFMODEvent* BreakSound;
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	UNiagaraSystem* BreakVFX;
	
	UFUNCTION(BlueprintCallable)
	virtual void ReplaceGC_Implementation() override;

private:
	bool HasBroken = false;
	float RageToAdd = 0.05f;

	UFUNCTION()
	void OnChaosBreakEvent(const FChaosBreakEvent& BreakEvent);
};
