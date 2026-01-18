// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/Melee/MeleeWeapon1.h"
#include "GameFramework/Character.h"
#include "SmashCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

AMeleeWeapon1::AMeleeWeapon1()
{
	//근접 무기는 메쉬 충돌 끄고 코드로 판정
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AMeleeWeapon1::StartFire()
{
	PerformAttack();
}

void AMeleeWeapon1::PerformAttack()
{
	if (!WeaponOwnerCharacter) return;
	//공격 범위계산
	FVector Start = WeaponOwnerCharacter->GetActorLocation();
	FVector Forward = WeaponOwnerCharacter->GetActorForwardVector();
	FVector End = Start + (Forward * AttackRange);

	// 판정 검사
	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(WeaponOwnerCharacter);

	bool bHit = GetWorld()->SweepSingleByChannel(
		HitResult, Start, End, FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(AttackRadius), Params);

	if (bDrawDebug)
	{
		DrawDebugSphere(GetWorld(), End, AttackRange, 12, bHit ? FColor::Green : FColor::Red, false, 1.0f);
	}

	if (bHit && HitResult.GetActor())
	{
		ACharacter* HitCharacter = Cast<ACharacter>(HitResult.GetActor());

		if (HitCharacter && HitCharacter != WeaponOwnerCharacter)
		{
			UGameplayStatics::ApplyDamage(HitCharacter, AttackDamage, WeaponOwnerCharacter->GetController(), this, UDamageType::StaticClass());

			FVector LaunchVel(0.0f, 0.0f, LaunchPower);
			HitCharacter->LaunchCharacter(LaunchVel, true, true);

			UE_LOG(LogTemp, Warning, TEXT("적 에어본 성공 앙기모띠~ 높이 : %f "), LaunchPower);
		}

	}

}
