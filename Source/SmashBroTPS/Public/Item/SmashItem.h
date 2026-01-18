// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SmashItem.generated.h"

UCLASS()
class SMASHBROTPS_API ASmashItem : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASmashItem();
	virtual void Use(class ASmashCharacter* User);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item")
	class  USphereComponent* MainCollider;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item")
	class UStaticMeshComponent* ItemMesh;

	UPROPERTY(VisibleAnywhere, Category = "Item")
	class USphereComponent* MagnetSphere;
	UPROPERTY(VisibleAnywhere, Category = "Item")
	class URotatingMovementComponent* RotatingMovement;
	

	UPROPERTY(EditAnywhere, Category = "Item FX")
	float BobAmplitude = 15.0f; // 위아래 폭
	UPROPERTY(EditAnywhere, Category = "Item FX")
	float BobSpeed = 2.0f; // 위아래 속도

	float RunningTime = 0.0f; //시간누적

	// 자석설정
	class ASmashCharacter* TargetCharacter;
	float MagnetSpeed = 1500.0f;
public:
	UFUNCTION()
	void OnMagnetOverlap(UPrimitiveComponent* OverlappedComp, 
		AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex, 
		bool bFromSweep, 
		const FHitResult& SweepResult);
	virtual void AcquireItem(class ASmashCharacter* Character); // 획득
	// 스포너가 아이템 낳으면서 자기 자신을 등록하는 함수
	void SetSpawner(class ASmashItemSpawner* Spawner) { ParentSpawner = Spawner; }
	UPROPERTY()
	class ASmashItemSpawner* ParentSpawner;
};	
