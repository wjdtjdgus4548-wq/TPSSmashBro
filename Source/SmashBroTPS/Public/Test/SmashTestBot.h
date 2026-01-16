// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SmashCharacter.h"
#include "SmashTestBot.generated.h"

UCLASS()
class SMASHBROTPS_API ASmashTestBot : public ASmashCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ASmashTestBot();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void AutoFire();

	UPROPERTY(EditAnywhere, Category = "Test")
	float ShootInterval = 0.15f;
};
