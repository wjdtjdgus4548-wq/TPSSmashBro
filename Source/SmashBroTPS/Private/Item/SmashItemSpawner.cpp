// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/SmashItemSpawner.h"

// Sets default values
ASmashItemSpawner::ASmashItemSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

}

// Called when the game starts or when spawned
void ASmashItemSpawner::BeginPlay()
{
	Super::BeginPlay();
	//시작하자마자 하나 소환해뿜
	SpawnRandomItem();
}

void ASmashItemSpawner::SpawnRandomItem()
{
	if (ItemClasses.Num() == 0) return;
	if (SpawnedItem && IsValid(SpawnedItem)) return;
	int32 RandomIndex = FMath::RandRange(0, ItemClasses.Num() - 1);
	TSubclassOf<ASmashItem>SelectedItemClass = ItemClasses[RandomIndex];
	if (SelectedItemClass)
	{
		FVector SpawnLoc = GetActorLocation() + FVector(0, 0, SpawnHeight);
		FRotator SpawnRot = FRotator::ZeroRotator;

		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;

		SpawnedItem = GetWorld()->SpawnActor<ASmashItem>(SelectedItemClass, SpawnLoc, SpawnRot, SpawnParams);
		SpawnedItem->SetSpawner(this);
	}
	
}

void ASmashItemSpawner::OnItemTaken()
{
	SpawnedItem = nullptr;

	FTimerHandle Handle;
	GetWorld()->GetTimerManager().SetTimer(Handle, this, &ASmashItemSpawner::SpawnRandomItem, RespawnTime, false);
}
