// Fill out your copyright notice in the Description page of Project Settings.


#include "Gamemode/SmashGameModeBase.h"

#include "Gamemode/SmashGameStateBase.h"
#include "Gamemode/SmashPlayerController.h"


ASmashGameModeBase::ASmashGameModeBase()
{
	PlayerControllerClass = ASmashPlayerController::StaticClass();
	GameStateClass = ASmashGameStateBase::StaticClass();
}