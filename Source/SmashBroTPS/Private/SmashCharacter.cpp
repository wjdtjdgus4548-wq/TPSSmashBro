#include "SmashCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Camera/CameraShakeBase.h"
#include "Weapon/Guns/SmashWeapon.h"
#include "EnhancedInputComponent.h"
#include "Components/WidgetComponent.h"
#include "InputAction.h"
#include "InputCoreTypes.h"
#include "Kismet/KismetMathLibrary.h"
#include "Item/SmashItem.h"
#include "Item/SmashItemSpawner.h"

ASmashCharacter::ASmashCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	DamagePercent = 0.0f;

	
	// --- UI 설정 ---
	OverheadWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("OverheadWidget_Final"));

	// *** [핵심] 생성자에서 Root(캡슐)에 붙여둠. 이걸로 충분함! ***
	OverheadWidget->SetupAttachment(GetRootComponent());

	// 위치: 머리 위로 올림 (캡슐 기준이므로 흔들림 없음)
	OverheadWidget->SetRelativeLocation(FVector(0.0f, 0.0f, 280.0f));
	OverheadWidget->SetWidgetSpace(EWidgetSpace::World);
	OverheadWidget->SetDrawSize(FVector2D(150.0f, 150.0f));
	OverheadWidget->SetTickMode(ETickMode::Enabled);

	// --- 카메라 설정 ---
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 10.0f;
	CameraBoom->SocketOffset = FVector(0.0f, 70.0f, 30.0f);

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// --- 기본 캐릭터 회전 및 점프 설정 ---
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->bOrientRotationToMovement = true;
		MoveComp->RotationRate = FRotator(0.f, 540.f, 0.f);
		MoveComp->AirControl = 0.6f;
		MoveComp->GravityScale = 1.8f;
		MoveComp->JumpZVelocity = 720.f;
		MoveComp->BrakingDecelerationFalling = 0.f;
		MoveComp->MaxWalkSpeed = 600.f;
	}
	JumpMaxCount = 2;
}

void ASmashCharacter::BeginPlay()
{
	Super::BeginPlay();

	BaseWalkSpeed = WalkSpeed;
	BaseSprintSpeed = SprintSpeed;
	RefreshMoveSpeed();


	// --- 무기 스폰 및 부착 ---
	if (WeaponClass)
	{
		if (UWorld* World = GetWorld())
		{
			FActorSpawnParameters SP;
			SP.Owner = this;
			SP.Instigator = this;

			CurrentWeapon = World->SpawnActor<ASmashWeapon>(WeaponClass, SP);
			if (CurrentWeapon && GetMesh())
			{
				CurrentWeapon->SetWeaponOwner(this);
				const FName SocketName = TEXT("WeaponSocket"); // 스켈레톤 소켓 이름
				CurrentWeapon->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketName);
			}
		}
	}
	if (IsLocallyControlled() && CrosshairWidget)
	{
		CrosshairWidget = CreateWidget<UUserWidget>(GetWorld(), CrosshairWidgetClass);
		if (CrosshairWidget)
		{
			CrosshairWidget->AddToViewport(); //뷰포트에 세팅
		}
	}
}

/* --------------------------------------------------------------------------
 * 매 프레임 업데이트 (Tick)
 * -------------------------------------------------------------------------- */
void ASmashCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// 1. 슬로우 타이머 업데이트
	if (SlowLeft > 0.0f)
	{
		SlowLeft -= DeltaSeconds;
		if (SlowLeft <= 0.0f)
		{
			SlowLeft = 0.0f;
			SlowPercentActive = 0.0f;
			RefreshMoveSpeed();
		}
	}

	// 2. 대쉬 쿨다운 및 조작 잠금 타이머
	if (DashCooldownLeft > 0.0f) DashCooldownLeft = FMath::Max(0.0f, DashCooldownLeft - DeltaSeconds);
	if (DashControlLockLeft > 0.0f) DashControlLockLeft = FMath::Max(0.0f, DashControlLockLeft - DeltaSeconds);

	// 3. 대쉬 상태 업데이트 (Flying 모드 이동)
	if (bDashing) TickDash(DeltaSeconds);

	// 4. 대쉬 종료 후 부드러운 속도 복구 (Blending Out)
	if (bDashBlendingOut)
	{
		if (UCharacterMovementComponent* M = GetCharacterMovement())
		{
			DashBlendLeft -= DeltaSeconds;
			float Alpha = (DashEndBlendTime > 0.0f) ? FMath::Clamp(1.0f - (DashBlendLeft / DashEndBlendTime), 0.0f, 1.0f) : 1.0f;
			M->Velocity = FMath::Lerp(DashBlendStartVel, DashBlendTargetVel, Alpha);
		}
		if (DashBlendLeft <= 0.0f) bDashBlendingOut = false;
	}

	// 5. 히트스턴 타이머 및 이동 제한 처리
	if (HitStunLeft > 0.0f)
	{
		HitStunLeft -= DeltaSeconds;
		if (!bHitStunActive) // 히트스턴 시작 시 1회 처리
		{
			bHitStunActive = true;
			if (UCharacterMovementComponent* M = GetCharacterMovement())
			{
				SavedMaxWalkSpeed = M->MaxWalkSpeed;
				M->MaxWalkSpeed = 0.0f;
			}
		}
	}
	else if (bHitStunActive) // 히트스턴 종료 시 1회 처리
	{
		bHitStunActive = false;
		RefreshMoveSpeed();
	}
	if (OverheadWidget)
	{
		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			if (PC->PlayerCameraManager)
			{
				// 카메라가 보고 있는 방향을 가져옴
				FRotator CamRot = PC->PlayerCameraManager->GetCameraRotation();

				// 카메라와 마주보게 하기 위해 Yaw에 180도 더함 (Pitch도 넣어서 위아래도 따라가게 함)
				OverheadWidget->SetWorldRotation(FRotator(CamRot.Pitch * -1.0f, CamRot.Yaw + 180.0f, 0.0f));
			}
		}
	}
}

/* --------------------------------------------------------------------------
 * 입력 바인딩 및 기본 이동 (Input & Basic Move)
 * -------------------------------------------------------------------------- */
void ASmashCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (IA_Move) EIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &ASmashCharacter::Move);
		if (IA_Look) EIC->BindAction(IA_Look, ETriggerEvent::Triggered, this, &ASmashCharacter::Look);
		if (IA_Jump)
		{
			EIC->BindAction(IA_Jump, ETriggerEvent::Started, this, &ASmashCharacter::JumpPressed);
			EIC->BindAction(IA_Jump, ETriggerEvent::Completed, this, &ASmashCharacter::JumpReleased);
		}
		if (IA_Sprint)
		{
			EIC->BindAction(IA_Sprint, ETriggerEvent::Started, this, &ASmashCharacter::SprintStarted);
			EIC->BindAction(IA_Sprint, ETriggerEvent::Completed, this, &ASmashCharacter::SprintEnded);
		}
		if (IA_Fire)
		{
			EIC->BindAction(IA_Fire, ETriggerEvent::Started, this, &ASmashCharacter::FireStarted);
			EIC->BindAction(IA_Fire, ETriggerEvent::Completed, this, &ASmashCharacter::FireEnded);
		}
		if (IA_Reload) EIC->BindAction(IA_Reload, ETriggerEvent::Started, this, &ASmashCharacter::ReloadPressed);
		if (IA_Use) EIC->BindAction(IA_Use, ETriggerEvent::Started, this, &ASmashCharacter::PressItemKey);
	}

	// 구형 입력 방식을 사용한 더블탭 대쉬 키 바인딩
	if (PlayerInputComponent)
	{
		PlayerInputComponent->BindKey(EKeys::W, IE_Pressed, this, &ASmashCharacter::DashKey_ForwardPressed);
		PlayerInputComponent->BindKey(EKeys::S, IE_Pressed, this, &ASmashCharacter::DashKey_BackPressed);
		PlayerInputComponent->BindKey(EKeys::A, IE_Pressed, this, &ASmashCharacter::DashKey_LeftPressed);
		PlayerInputComponent->BindKey(EKeys::D, IE_Pressed, this, &ASmashCharacter::DashKey_RightPressed);
	}
}

void ASmashCharacter::Move(const FInputActionValue& Value)
{
	if (bDashing || DashControlLockLeft > 0.0f || HitStunLeft > 0.0f || !Controller) return;

	const FVector2D MoveValue = Value.Get<FVector2D>();
	const FRotator YawRot(0.f, Controller->GetControlRotation().Yaw, 0.f);

	const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);

	AddMovementInput(Forward, MoveValue.Y);
	AddMovementInput(Right, MoveValue.X);
}

void ASmashCharacter::Look(const FInputActionValue& Value)
{
	if (!Controller) return;
	const FVector2D LookValue = Value.Get<FVector2D>();
	AddControllerYawInput(LookValue.X * LookSensitivity);
	AddControllerPitchInput(LookValue.Y * LookSensitivity);
}

void ASmashCharacter::JumpPressed() { Super::Jump(); }
void ASmashCharacter::JumpReleased() { Super::StopJumping(); }
void ASmashCharacter::SprintStarted() { bSprinting = true; RefreshMoveSpeed(); }
void ASmashCharacter::SprintEnded() { bSprinting = false; RefreshMoveSpeed(); }

void ASmashCharacter::RefreshMoveSpeed()
{
	if (UCharacterMovementComponent* M = GetCharacterMovement())
	{
		const float Base = bSprinting ? SprintSpeed : WalkSpeed;
		const float Mult = 1.0f - FMath::Clamp(SlowPercentActive, 0.0f, 0.95f);
		M->MaxWalkSpeed = Base * Mult;
	}
}

/* --------------------------------------------------------------------------
 * 대쉬 시스템 로직 (Dash System)
 * -------------------------------------------------------------------------- */
void ASmashCharacter::TryDashFromDigitalTap(const FVector2D& Dir2D)
{
	if ((bDisableDashWhileSprinting && bSprinting) || bDashing || DashControlLockLeft > 0.0f || DashCooldownLeft > 0.0f) return;

	UCharacterMovementComponent* M = GetCharacterMovement();
	if (!M) return;

	const bool bInAir = M->IsFalling();
	if (bInAir && AirDashUsedCount >= MaxAirDashCount) return;

	const float Now = GetWorld()->GetTimeSeconds();
	float* LastTapTime = nullptr;

	if (Dir2D.Y > 0.5f) LastTapTime = &LastTapForward;
	else if (Dir2D.Y < -0.5f) LastTapTime = &LastTapBack;
	else if (Dir2D.X > 0.5f) LastTapTime = &LastTapRight;
	else if (Dir2D.X < -0.5f) LastTapTime = &LastTapLeft;

	if (LastTapTime)
	{
		if ((Now - *LastTapTime) <= DoubleTapWindow)
		{
			StartDash(GetWorldDirFrom2DInput(Dir2D), bInAir);
			*LastTapTime = -9999.f;
			if (bInAir) AirDashUsedCount++;
		}
		else *LastTapTime = Now;
	}
}

void ASmashCharacter::StartDash(const FVector& WorldDir, bool bInAirDash)
{
	UCharacterMovementComponent* M = GetCharacterMovement();
	if (!M) return;

	bDashBlendingOut = false;
	bDashing = true;
	DashTimeLeft = DashDuration;
	DashCooldownLeft = DashCoolDown;
	DashControlLockLeft = DashControlLock;

	DashDir2D = WorldDir;
	DashDir2D.Z = 0.0f;
	DashDir2D.Normalize();

	DashSpeed = (DashDuration > 0.001f) ? DashDistance / DashDuration : 0.0f;
	bDashStartedOnGround = M->IsMovingOnGround();
	SavedGravityScale = M->GravityScale;

	M->SetMovementMode(MOVE_Flying);
	M->GravityScale = 0.0f;
	M->Velocity = DashDir2D * DashSpeed;
}

void ASmashCharacter::TickDash(float DeltaSeconds)
{
	UCharacterMovementComponent* M = GetCharacterMovement();
	if (!M) return;

	FHitResult Hit;
	M->SafeMoveUpdatedComponent(DashDir2D * DashSpeed * DeltaSeconds, GetActorRotation(), true, Hit);

	if (bDashStopOnWallHit && Hit.IsValidBlockingHit())
	{
		StopDash();
		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			if (PC->PlayerCameraManager && DashWallHitShakeClass)
				PC->PlayerCameraManager->StartCameraShake(DashWallHitShakeClass, DashWallHitShakeScale);
		}
		bDashBlendingOut = false;
		LaunchCharacter(Hit.Normal * DashWallKnockbackStrength + FVector(0, 0, DashWallKnockbackUp), true, true);
		return;
	}

	DashTimeLeft -= DeltaSeconds;
	if (DashTimeLeft <= 0.0f) StopDash();
}

void ASmashCharacter::StopDash()
{
	bDashing = false;
	if (UCharacterMovementComponent* M = GetCharacterMovement())
	{
		M->GravityScale = SavedGravityScale;
		M->SetMovementMode(bDashStartedOnGround ? MOVE_Walking : MOVE_Falling);
		RefreshMoveSpeed();

		DashBlendStartVel = M->Velocity;
		DashBlendTargetVel = DashBlendStartVel.GetSafeNormal2D() * M->MaxWalkSpeed;
		DashBlendLeft = DashEndBlendTime;
		bDashBlendingOut = true;
	}
}

void ASmashCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	AirDashUsedCount = 0;
	if (bDashing) StopDash();
}

FVector ASmashCharacter::GetWorldDirFrom2DInput(const FVector2D& MoveValue) const
{
	if (!Controller) return GetActorForwardVector();
	const FRotator YawRot(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
	FVector Dir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X) * MoveValue.Y + FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y) * MoveValue.X;
	return Dir.IsNearlyZero() ? GetActorForwardVector() : Dir.GetSafeNormal();
}

/* --------------------------------------------------------------------------
 * 무기 및 전투 (Weapon & Combat)
 * -------------------------------------------------------------------------- */
void ASmashCharacter::FireStarted() { if (CurrentWeapon && !bDashing) CurrentWeapon->StartFire(); }
void ASmashCharacter::FireEnded() { if (CurrentWeapon) CurrentWeapon->StopFire(); }
void ASmashCharacter::ReloadPressed() { if (CurrentWeapon && !bDashing) CurrentWeapon->Reload(); }



void ASmashCharacter::ApplyCC(const FSmashCCData& CC, float DamageAmount)
{
	// 퍼센트 누적
	DamagePercent += DamageAmount;

	int32 CurrentStage = FMath::FloorToInt(DamagePercent / 100.0f);
	float CurrentAlpha = (DamagePercent - (CurrentStage * 100.0f)) / 100.0f;

	//블루프린트 이벤트 호출
	OnDamageUIUpdated(DamagePercent, CurrentStage, CurrentAlpha);

	// 슬로우 처리 AR에 맞았을때 뚝뚝 넉백은 없지만 짧고 강한슬로우로 뚝뚝 끊어지는 느낌
	if (CC.SlowDuration > 0.0f && CC.SlowPercent > 0.0f)
	{
		SlowPercentActive = CC.SlowPercent;
		SlowLeft = CC.SlowDuration;
		RefreshMoveSpeed(); 
	}

	if (DamageAmount > 0.0f && IsLocallyControlled())
	{
		ApplyAimPunch(DamageAmount * 0.12f); // 큰 데미지 = 큰 대인저지력
	}

	if (!CC.KnockbackVelocity.IsNearlyZero())
	{
		// 이게임 중요 공식 기본넉백 * (1 + 현재 퍼센트)
		float KnockbackMultiplier = 1.0f + (DamagePercent / 100.0f);
		FVector ScaledKnockback = CC.KnockbackVelocity * KnockbackMultiplier;

		if (UCharacterMovementComponent* M = GetCharacterMovement()) M->StopMovementImmediately();
		LaunchCharacter(CC.KnockbackVelocity, true, true);
	}

	// 히트 스턴
	if (CC.HitStunSeconds > 0.0f)
	{
		HitStunLeft = FMath::Max(HitStunLeft, CC.HitStunSeconds);
		RefreshMoveSpeed();
	}

}



/* --------------------------------------------------------------------------
 * 피격 효과 및 cc
 * -------------------------------------------------------------------------- */

void ASmashCharacter::ApplyAimPunch(float Intensity)
{
	AddControllerPitchInput(-Intensity);
	AddControllerYawInput(FMath::RandRange(-Intensity * 0.5f, Intensity * 0.5f));
}

float ASmashCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{	
	//진짜 데미지 맞지? 확인용
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (ActualDamage <= 0.0f) return 0.0f;
	// ApplyCC으로 토스
	FSmashCCData EmptyCC;
	ApplyCC(EmptyCC, ActualDamage);

	//로그
	UE_LOG(LogTemp, Warning, TEXT("=== Hit! Damage: %f, Total: %f ==="), ActualDamage, DamagePercent);

	return ActualDamage;
}
/* --------------------------------------------------------------------------
 * 아이템
 * -------------------------------------------------------------------------- */
void ASmashCharacter::AcquireItem(ASmashItem* NewItem)
{	
	// 아이템을 이미 가지고있으면 아이템 못먹음
	if (CurrentItem != nullptr)return;

	UE_LOG(LogTemp, Warning, TEXT("아이템 획득 %s"), *NewItem->GetName());
	if (NewItem->ParentSpawner)
	{
		NewItem->ParentSpawner->OnItemTaken();
	}

	//슬롯에 저장
	CurrentItem = NewItem;
	//맵에서 안보이게 숨기고 충돌끄기
	NewItem->SetActorHiddenInGame(true);
	NewItem->SetActorEnableCollision(false);
	NewItem->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT("ItemSocket"));
	if (UPrimitiveComponent* Root = Cast<UPrimitiveComponent>(NewItem->GetRootComponent()))
	{
		Root->SetSimulatePhysics(false);
	}
	NewItem->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT("ItemSocket"));
}

void ASmashCharacter::PressItemKey()
{
	//아이템이 없으면 일단 무시
	if (CurrentItem == nullptr) return;
	//아이템 사용
	CurrentItem->Use(this);
	//사용 했으니깐 없어짐
	CurrentItem->Destroy();
	CurrentItem = nullptr;
	UE_LOG(LogTemp, Warning, TEXT("아이템 사용 완료 및 소멸!"));
}


// 더블탭 입력 래퍼 함수들
void ASmashCharacter::DashKey_ForwardPressed() { TryDashFromDigitalTap(FVector2D(0.f, 1.f)); }
void ASmashCharacter::DashKey_BackPressed() { TryDashFromDigitalTap(FVector2D(0.f, -1.f)); }
void ASmashCharacter::DashKey_LeftPressed() { TryDashFromDigitalTap(FVector2D(-1.f, 0.f)); }
void ASmashCharacter::DashKey_RightPressed() { TryDashFromDigitalTap(FVector2D(1.f, 0.f)); }