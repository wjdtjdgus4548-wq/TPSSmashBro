// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/Guns/SmashWeapon.h"
#include "SmashCharacter.h"
#include "Components/SkeletalMeshComponent.h"

// Sets default values
ASmashWeapon::ASmashWeapon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	SetRootComponent(WeaponMesh); // 무기 메쉬를 루트로 잡아야 소켓에 이쁘게 붙는대용

	//충돌설정 보통 캐릭터랑 충돌안하게 설정
	WeaponMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

// Called when the game starts or when spawned
void ASmashWeapon::BeginPlay()
{
	Super::BeginPlay();
	
}

void ASmashWeapon::StartFire()
{
	// 자식 클래스(AR, Shotgun)에서 구현할 것임. 
	// 여기는 비워두거나 로그만 찍음.
	// UE_LOG(LogTemp, Warning, TEXT("Base Weapon Fire!")); 
}

void ASmashWeapon::StopFire()
{
}

void ASmashWeapon::Reload()
{
}

void ASmashWeapon::SetWeaponOwner(ASmashCharacter* NewOwner)
{
	WeaponOwnerCharacter = NewOwner;
}

