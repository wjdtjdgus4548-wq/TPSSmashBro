// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SmashWeapon.generated.h"

UCLASS()
class SMASHBROTPS_API ASmashWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASmashWeapon();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	virtual void StartFire();
	virtual void StopFire();
	virtual void Reload();

	void SetWeaponOwner(class ASmashCharacter* NewOwner);

protected:
	UPROPERTY(VisibleAnywhere, Category = "Weapon Properties")
	USkeletalMeshComponent* WeaponMesh;

	UPROPERTY(VisibleAnywhere, Category = "Weapon Properties")
	class ASmashCharacter* WeaponOwnerCharacter;
	UPROPERTY(EditAnywhere, Category = "Weapon Properties")
	class UParticleSystem* MuzzleFlash;
	UPROPERTY(EditAnywhere, Category = "WepaonStats")
	float Damage = 10.0f;
	UPROPERTY(EditAnywhere, Category = "WepaonStats")
	float Range = 5000.0f;
};
