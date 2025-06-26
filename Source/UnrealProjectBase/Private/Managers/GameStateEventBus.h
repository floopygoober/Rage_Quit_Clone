#pragma once
#include "GameFramework/GameStateBase.h"
#include "GameStateEventBus.generated.h"

// The GSM will hold all of the delegates that we would want to bus in our game
// This will be used initally for the ui and bot on death events but can scale to any other system we want to use
// you will use a binding component to then get the game state managerptr and add unique dynamics to the delelgates within
// the main goal of this is to decouple a lot of the dependancies within our game and make scaling these systems easier. 

//for each 
UCLASS()
class AGameStateEventBus : public AGameStateBase
{
	GENERATED_BODY()
public:

#pragma region Delegates
	// delegate for bot death events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBotDeath, AActor*, DeadBot);
	
#pragma endregion

	//expand the propeperties as you need to and make sure to add a matching Delegate for it. 
#pragma region Events
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Death Events")
	FOnBotDeath OnBotDeath;

#pragma endregion

#pragma region Functions
	// put any functions in here. 
#pragma endregion
};
