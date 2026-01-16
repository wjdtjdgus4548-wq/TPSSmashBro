// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Combat/SmashCrowdControlTypes.h"
#include "SmashCCData.generated.h"


USTRUCT(BlueprintType)
struct FSmashCCData
{
	GENERATED_BODY()

	// 어떤 CC인지(대쉬 중 무시/끊김 판단에 씀)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CC")
	ESmashCCType CCType = ESmashCCType::None;

	// 슬로우: 0.0이면 없음, 0.2면 20% 느려짐
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CC", meta = (ClampMin = "0.0", ClampMax = "0.95"))
	float SlowPercent = 0.0f;

	// 슬로우 지속시간
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CC", meta = (ClampMin = "0.0"))
	float SlowDuration = 0.0f;

	// 넉백(일단 기본총은 0으로)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CC")
	FVector KnockbackVelocity = FVector::ZeroVector;

	// 스턴(일단 기본총은 0으로)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CC", meta = (ClampMin = "0.0"))
	float HitStunSeconds = 0.0f;
};


