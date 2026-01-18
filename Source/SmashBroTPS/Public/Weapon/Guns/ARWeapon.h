// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapon/Guns/SmashWeapon.h"
#include "ARWeapon.generated.h"

class USkeletalMeshComponent;
class UCameraComponent;
class ASmashCharacter;
class ASmashProjectile;

UCLASS()
class SMASHBROTPS_API AARWeapon : public ASmashWeapon
{
	GENERATED_BODY()
	
public:	
	virtual void BeginPlay() override;
	virtual void StartFire() override;
	virtual void StopFire() override;
	virtual void Reload() override;

protected:
	void Fire(); //실제 총알 발사 로직 레이케스트

	FTimerHandle FireTimer;
	//연사 속도
	UPROPERTY(EditAnywhere, Category = "Weapon Status")
	float FireRate = 0.1f;
	// 탄창에 들어갈 최대총알수
	UPROPERTY(EditAnywhere, Category = "Weapon Stats")
	int32 MaxAmmo = 30;
	// 현재 들어가있는 총알수 
	UPROPERTY(VisibleAnywhere, Category = "Weapon Stats")
	int32 CurrentAmmo;
	//총알클래스 넣을곳
	UPROPERTY(EditAnywhere, Category = "Weapon Stats")
	TSubclassOf<class ASmashProjectile> ProjectileClass;
	UPROPERTY(EditAnywhere, Category = "Effects")
	TSubclassOf<class UCameraShakeBase> FireShakeClass;
protected:
	bool bUseFirstSocket = true; // 이번에 쏠 총구가 1번인가 아닌가 (1번이면 트루 , 2번이면 폴스)
};
