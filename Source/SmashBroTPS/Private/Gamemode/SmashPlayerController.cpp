// Fill out your copyright notice in the Description page of Project Settings.


#include "Gamemode/SmashPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"

ASmashPlayerController::ASmashPlayerController()
{
	bShowMouseCursor = false;

	// TPS 템플릿 느낌
	DefaultMouseCursor = EMouseCursor::Default;

}
void ASmashPlayerController::BeginPlay()
{
	Super::BeginPlay();

	//UE_LOG(LogTemp, Warning, TEXT("[PC] BeginPlay. PC=%s Local=%d"),
		//*GetNameSafe(this),
	//	IsLocalController() ? 1 : 0);

	if (ULocalPlayer* LP = GetLocalPlayer())
	{
		UEnhancedInputLocalPlayerSubsystem* Subsystem = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
		//UE_LOG(LogTemp, Warning, TEXT("[PC] LocalPlayer OK. Subsystem=%s"), *GetNameSafe(Subsystem));

		if (Subsystem)
		{
			//UE_LOG(LogTemp, Warning, TEXT("[PC] DefaultMappingContext=%s"), *GetNameSafe(DefaultMappingContext));
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
				//UE_LOG(LogTemp, Warning, TEXT("[PC] MappingContext Added!"));
			}
		}
	}
	else
	{
		//UE_LOG(LogTemp, Warning, TEXT("[PC] GetLocalPlayer() NULL (이거면 IMC 못 넣음)"));
	}
}

void ASmashPlayerController::OnPossess(APawn* InPawn)
{

	Super::OnPossess(InPawn);

	//UE_LOG(LogTemp, Warning, TEXT("[PC] OnPossess. Pawn=%s Class=%s"),
		//*GetNameSafe(InPawn),
		//InPawn ? *InPawn->GetClass()->GetName() : TEXT("NULL"));
}
