// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapon/Guns/SmashWeapon.h"
#include "MeleeWeapon1.generated.h"

/**
 * 
 */
UCLASS()
class SMASHBROTPS_API AMeleeWeapon1 : public ASmashWeapon
{
	GENERATED_BODY()

public:
	AMeleeWeapon1();

	virtual void StartFire() override;

protected:
	void PerformAttack();

	//스탯설정
	UPROPERTY(EditAnywhere, Category = "Melee Stats")
	float AttackDamage = 30.0f;
	UPROPERTY(EditAnywhere, Category = "Melee Stats")
	float AttackRange = 150.0f;
	UPROPERTY(EditAnywhere, Category = "Melee Stats")
	float AttackRadius = 60.0f;
	UPROPERTY(EditAnywhere, Category = "Melee Stats")
	float LaunchPower = 1200.0f;
	UPROPERTY(EditAnywhere, Category = "Debug")
	bool bDrawDebug = true; // 히트박스 보이게 하는키
	
};
