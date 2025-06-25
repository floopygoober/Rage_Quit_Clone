#pragma once
#include "GameFramework/GameStateBase.h"


// The GSM will hold all of the delegates that we would want to bus in our game
// This will be used initally for the ui and bot on death events but can scale to any other system we want to use
// you will use a binding component to then get the game state managerptr and add unique dynamics to the delelgates within
// the main goal of this is to decouple a lot of the dependancies within our game and make scaling these systems easier. 


class GameStateManager : AGameStateBase
{

	public:
	
};
