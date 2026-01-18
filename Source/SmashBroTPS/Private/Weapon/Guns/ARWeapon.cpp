// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/Guns/ARWeapon.h"
#include "Weapon/Bullet/SmashProjectile.h"
#include "SmashCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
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
	DrawDebugSphere(GetWorld(), MuzzleLoc, 10.0f, 8, FColor::Green, false, 1.0f);
	// 목표 지점 계산 (화면 중앙이 어디를 보고 있나?)

	FVector CameraLoc;
	FRotator CameraRot;
	WeaponOwnerCharacter->GetController()->GetPlayerViewPoint(CameraLoc, CameraRot);

	FVector ActorLoc = WeaponOwnerCharacter->GetActorLocation();
	FVector CameraForward = CameraRot.Vector();
	
	
	FVector TraceStart = ActorLoc + (CameraForward * 200.0f);
	FVector TraceEnd = TraceStart + (CameraForward * 20000.f); // 아주 멀리
	FVector HitTarget = TraceEnd; // 허공이면 여기로

	// 화면 중앙으로 레이저 한 번 쏴서 어디 닿나 봄 (조준 보정용)
	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(WeaponOwnerCharacter);

	if (GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECC_Visibility, Params))
	{
	
		// 맞은 곳이 총구보다 더 가깝다면?
		float DistanceToHit = (HitResult.ImpactPoint - CameraLoc).Size();
		float DistanceToMuzzle = (MuzzleLoc - CameraLoc).Size();

		float DistanceFromActor = (HitResult.ImpactPoint - WeaponOwnerCharacter->GetActorLocation()).Size();


		if (DistanceToHit < DistanceToMuzzle|| DistanceFromActor < 250.0f)
		{
			// "이건 내 등 뒤에 있는 거다. 무시하고 정면으로 쏴라."
			HitTarget = TraceEnd;
		}
		else
		{
			// 내 총구보다 멀리 있는 정당한 타겟임!
			HitTarget = HitResult.ImpactPoint;
		}
	}

	//  발사 각도 계산 (가장 정확한 함수)
	FRotator LaunchRotation = UKismetMathLibrary::FindLookAtRotation(MuzzleLoc, HitTarget);

	// 이제 초록선이 깔끔하게 정면으로 뻗는지 확인!
	DrawDebugLine(GetWorld(), MuzzleLoc, HitTarget, FColor::Green, false, 1.0f, 0, 1.0f);

	// 4. 총알 소환
	if (ProjectileClass)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = WeaponOwnerCharacter;
		SpawnParams.Instigator = WeaponOwnerCharacter;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		GetWorld()->SpawnActor<ASmashProjectile>(ProjectileClass, MuzzleLoc, LaunchRotation, SpawnParams);
	}

	// 5. 이펙트 및 에임 쉐이크
	if (MuzzleFlash && WeaponMesh)
	{
		UGameplayStatics::SpawnEmitterAttached(MuzzleFlash, WeaponMesh, CurrentSocketName);
	}

	if (FireShakeClass)
	{
		if (APlayerController* PC = Cast<APlayerController>(WeaponOwnerCharacter->GetController()))
		{
			PC->ClientStartCameraShake(FireShakeClass);
		}
	}

	CurrentAmmo--;
}
