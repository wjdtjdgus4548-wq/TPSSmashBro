// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Combat/SmashCCData.h"
#include "CCDebugDummy.generated.h"

class ASmashCharacter;

UCLASS()
class SMASHBROTPS_API ACCDebugDummy : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACCDebugDummy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void SetupInput();

	void TestCC_1();
	void TestCC_2();
	void TestCC_3();

protected:
	UPROPERTY(EditInstanceOnly, Category = "Debug|CC")
	TObjectPtr<ASmashCharacter> TargetCharacter;

	UPROPERTY(EditAnywhere, Category = "Debug|CC")
	bool bEnableInputForTest = true;

	UPROPERTY(EditAnywhere, Category = "Debug|CC")
	int32 InputPlayerIndex = 0;

	// ✅ 에디터에서 마음대로 설정 (기본공격=슬로우만 / 넉백/스턴 0으로 끔)
	UPROPERTY(EditAnywhere, Category = "Debug|CC")
	FSmashCCData CCData_1;

	UPROPERTY(EditAnywhere, Category = "Debug|CC")
	FSmashCCData CCData_2;

	UPROPERTY(EditAnywhere, Category = "Debug|CC")
	FSmashCCData CCData_3;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


};
