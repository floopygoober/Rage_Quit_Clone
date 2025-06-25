#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MyGameInstanceSubsystem.generated.h"

// This is also going to completely change based on rohit advice
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyDeath, AActor*, DeadEnemy);

UCLASS()
class UMyGameInstanceSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:

	// // Expose the delegate to blueprints :)
	// UPROPERTY(BlueprintAssignable, Category="Events")
	// FOnEnemyDeath OnEnemyDeath;
	//
	// // the callable function that i can fire off in blueprints if needed.
	// UFUNCTION(BlueprintCallable, Category="Events")
	// void NotifyEnemyDeath(AActor* DeadEnemy);
};
