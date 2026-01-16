// Fill out your copyright notice in the Description page of Project Settings.


#include "Test/SmashTestBot.h"
#include "TimerManager.h"
#include "SmashCharacter.h"
#include "Weapon/Guns/ARWeapon.h"

ASmashTestBot::ASmashTestBot() {}

void ASmashTestBot::BeginPlay()
{
    Super::BeginPlay();

    // 플레이어를 찾아서 바라보게 하기
    if (APawn* Player = GetWorld()->GetFirstPlayerController()->GetPawn())
    {
        FVector Dir = Player->GetActorLocation() - GetActorLocation();
        Dir.Z = 0; // 바닥 평면 기준으로 회전
        SetActorRotation(Dir.Rotation());
    }

    FTimerHandle TH;
    GetWorldTimerManager().SetTimer(TH, this,
        &ASmashTestBot::AutoFire, ShootInterval, true, 1.0f);
}

void ASmashTestBot::AutoFire()
{
	// 이제 부모(ASmashCharacter)의 변수와 함수를 인식함!
	if (CurrentWeapon)
	{
		FireStarted();
	}
}