// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item/SmashItem.h"
#include "SmashItemSpawner.generated.h"

UCLASS()
class SMASHBROTPS_API ASmashItemSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASmashItemSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	//소환할 아이템 후보리스트 나중에 에디터에서 채워넣기
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner")
	TArray<TSubclassOf<ASmashItem>> ItemClasses;

	UPROPERTY(EditAnywhere, Category = "Spawner")
	float SpawnHeight = 50.0f;
	UPROPERTY(EditAnywhere, Category = "Spawner")
	float RespawnTime = 10.0f;

	//현재 소환된 아이템 기억
	UPROPERTY()
	ASmashItem* SpawnedItem;
	//아이템 소환 함수
	void SpawnRandomItem();

public:
	//아이템 먹혔거나 파괴됬을때 호출
	void OnItemTaken();


};
