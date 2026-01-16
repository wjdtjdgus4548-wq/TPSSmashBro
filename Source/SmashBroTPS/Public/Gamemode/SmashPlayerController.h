// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SmashPlayerController.generated.h"

/**
 * 
 */

class UInputMappingContext;

UCLASS()
class SMASHBROTPS_API ASmashPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ASmashPlayerController();

protected:
	virtual void BeginPlay() override;
protected:
	// IMC를 PC에서 넣는방식 이게 추천이라고 함 난 몰?루 캐릭터 바껴도 입력세팅이 안정적이래여;; 
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

protected:
	virtual void OnPossess(APawn* InPawn) override;
	
};
