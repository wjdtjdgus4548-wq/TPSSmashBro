// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/Guns/ARWeapon.h"
#include "Weapon/Bullet/SmashProjectile.h"
#include "SmashCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

// Sets default values

void AARWeapon::BeginPlay()
{
	Super::BeginPlay();

	CurrentAmmo = MaxAmmo; //겜 시작하면 탄창 이빠이로 초기화
}

void AARWeapon::StartFire()
{
	// 총알 없으면 발사 시도하지 말기
	if (CurrentAmmo <= 0)
	{
		//TODO = 틱틱 소리 재생하기 
		return;
	}
	Fire();
	GetWorldTimerManager().SetTimer(FireTimer, this, &AARWeapon::Fire, FireRate, true);
}

void AARWeapon::StopFire()
{
	GetWorldTimerManager().ClearTimer(FireTimer);
}

void AARWeapon::Reload()
{
	if (CurrentAmmo >= MaxAmmo) return; // 총알 이빠이면 장전 하지말기
	
	CurrentAmmo = MaxAmmo;

	UE_LOG(LogTemp, Warning, TEXT("Reload Complete! Ammo: %d"), CurrentAmmo);

	//TODO 나중에 장전소리 추가
}
void AARWeapon::Fire()
{
	if (!WeaponOwnerCharacter || !WeaponOwnerCharacter->GetController()) return;
	if (CurrentAmmo <= 0) return; // 총알 체크

	// 소켓 위치 (총구)
	FName CurrentSocketName = bUseFirstSocket ? TEXT("Muzzle_03") : TEXT("Muzzle_04");
	bUseFirstSocket = !bUseFirstSocket; // 번갈아 쏘기

	FVector MuzzleLoc = WeaponMesh->GetSocketLocation(CurrentSocketName);

	// 목표 지점 계산 (화면 중앙이 어디를 보고 있나?)
	FVector CameraLoc;
	FRotator CameraRot;
	WeaponOwnerCharacter->GetController()->GetPlayerViewPoint(CameraLoc, CameraRot);
	FVector TraceEnd = CameraLoc + (CameraRot.Vector() * 20000.f); // 아주 멀리

	FVector HitTarget = TraceEnd; // 허공이면 여기로

	// 화면 중앙으로 레이저 한 번 쏴서 어디 닿나 봄 (조준 보정용)
	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(WeaponOwnerCharacter);

	bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, CameraLoc, TraceEnd, ECC_Visibility, Params);
	if (bHit)
	{
		HitTarget = HitResult.ImpactPoint;
	}

	// 발사 각도 계산 (총구 -> 목표 지점)
	// 이렇게 해야 총알이 크로스헤어로 정확히 날아감
	FRotator LaunchRotation = (HitTarget - MuzzleLoc).Rotation();
	//디버그용 나중에 지우기
	if (!ProjectileClass)
	{
		UE_LOG(LogTemp, Error, TEXT("야!!! ProjectileClass가 비었어! 블루프린트 확인해!"));
		return;
	}

	// 총알 소환! 
	if (ProjectileClass)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = WeaponOwnerCharacter; // 주인 설정 (중요: 그래야 팀킬 방지나 점수 계산 됨)
		SpawnParams.Instigator = WeaponOwnerCharacter;

		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		ASmashProjectile* SpawnedProjectile = GetWorld()->SpawnActor<ASmashProjectile>(
			ProjectileClass,
			MuzzleLoc,
			LaunchRotation,
			SpawnParams
		);
		if (SpawnedProjectile)
		{
			UE_LOG(LogTemp, Warning, TEXT("총알 소환 성공! 위치: %s"), *MuzzleLoc.ToString());
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("총알 소환 실패... (뭔가 막고 있나?)"));
		}
	}
	if (MuzzleFlash && WeaponMesh)
	{
		UGameplayStatics::SpawnEmitterAttached(MuzzleFlash, WeaponMesh, CurrentSocketName);
	}
	CurrentAmmo--;
}
