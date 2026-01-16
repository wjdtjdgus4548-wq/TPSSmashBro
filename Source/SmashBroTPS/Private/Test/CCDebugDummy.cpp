// Fill out your copyright notice in the Description page of Project Settings.


#include "Test/CCDebugDummy.h"

#include "SmashCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Combat/SmashCCData.h"

// Sets default values
ACCDebugDummy::ACCDebugDummy()
{
 	
	PrimaryActorTick.bCanEverTick = false;

	// 기본값(원거리 기본탄 느낌)
	CCData_1.CCType = ESmashCCType::None;
	CCData_1.SlowPercent = 0.0f;
	CCData_1.SlowDuration = 0.0f;
	CCData_1.KnockbackVelocity = FVector::ZeroVector;
	CCData_1.HitStunSeconds = 0.0f;

	// 스나 느낌(강 슬로우)
	CCData_2.CCType = ESmashCCType::None;
	CCData_2.SlowPercent = 0.0f;
	CCData_2.SlowDuration = 0.0f;
	CCData_2.KnockbackVelocity = FVector::ZeroVector;
	CCData_2.HitStunSeconds = 0.0f;

	// 예비(기본은 꺼둠)
	CCData_3.CCType = ESmashCCType::None;
	CCData_3.SlowPercent = 0.0f;
	CCData_3.SlowDuration = 0.0f;
	CCData_3.KnockbackVelocity = FVector::ZeroVector;
	CCData_3.HitStunSeconds = 0.0f;

}

// Called when the game starts or when spawned
void ACCDebugDummy::BeginPlay()
{
	Super::BeginPlay();
	// TargetCharacter가 비어있으면 Player0 잡기
	if (!TargetCharacter)
	{
		ACharacter* PC = UGameplayStatics::GetPlayerCharacter(this, 0);
		TargetCharacter = Cast<ASmashCharacter>(PC);
	}

	if (bEnableInputForTest)
	{
		SetupInput();
	}

	if (GEngine)
	{
		const FString Msg = TargetCharacter ? TEXT("[CCDebugDummy] Target OK") : TEXT("[CCDebugDummy] Target NULL");
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, Msg);
	}
	
}

void ACCDebugDummy::SetupInput()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, InputPlayerIndex);
	if (!PC)
	{
		return;
	}

	EnableInput(PC);

	if (!InputComponent)
	{
		return;
	}

	// 1 = Light CC, 2 = Heavy CC, 3 = Damage Only(지금은 로그만)
	InputComponent->BindKey(EKeys::One, IE_Pressed, this, &ACCDebugDummy::TestCC_1);
	InputComponent->BindKey(EKeys::Two, IE_Pressed, this, &ACCDebugDummy::TestCC_2);
	InputComponent->BindKey(EKeys::Three, IE_Pressed, this, &ACCDebugDummy::TestCC_3);
}

void ACCDebugDummy::TestCC_1()
{
	if (!TargetCharacter) return;

	TargetCharacter->ApplyCC(CCData_1);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Green, TEXT("CC Test: LIGHT"));
	}
}

void ACCDebugDummy::TestCC_2()
{
	if (!TargetCharacter) return;

	TargetCharacter->ApplyCC(CCData_2);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red, TEXT("CC Test: HEAVY"));
	}
}

void ACCDebugDummy::TestCC_3()
{
	if (!TargetCharacter) return;
	TargetCharacter->ApplyCC(CCData_3);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Yellow, TEXT("CC Test: DAMAGE ONLY (TODO)"));
	}
}

// Called every frame
void ACCDebugDummy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

