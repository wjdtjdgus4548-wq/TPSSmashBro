#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "Combat/SmashCrowdControlTypes.h"
#include "Combat/SmashCCData.h"
#include "Camera/CameraShakeBase.h"
#include "Components/WidgetComponent.h"

#include "SmashCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputAction;
class ASmashWeapon; // 교체

UCLASS()
class SMASHBROTPS_API ASmashCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ASmashCharacter();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void Landed(const FHitResult& Hit) override;

	/* --- 이동 및 대쉬 함수 --- */
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void JumpPressed();
	void JumpReleased();
	void SprintStarted();
	void SprintEnded();
	void RefreshMoveSpeed();

	void StartDash(const FVector& WorldDir, bool bInAirDash);
	void StopDash();
	void TickDash(float DeltaSeconds);
	FVector GetWorldDirFrom2DInput(const FVector2D& MoveValue) const;

	void DashKey_ForwardPressed();
	void DashKey_BackPressed();
	void DashKey_LeftPressed();
	void DashKey_RightPressed();
	void TryDashFromDigitalTap(const FVector2D& Dir2D);

	// HUD설정

	// 에디터에서WBP_넣을 칸 만들기
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<class UUserWidget> CrosshairWidgetClass;

	//포인터
	UPROPERTY()
	class UUserWidget* CrosshairWidget;

public:
	/* --- 전투 및 CC 관련 (봇이 써야 하므로 Public) --- */
	void FireStarted();
	void FireEnded();
	void ReloadPressed();
	void ApplyAimPunch(float Intensity);
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	UFUNCTION(BlueprintCallable, Category = "Combat|CC")
	void ApplyCC(const FSmashCCData& CC, float DamageAmount = 0.0f);

	

	UFUNCTION(BlueprintCallable, Category = "Combat|CC")
	bool IsInHitStun() const { return HitStunLeft > 0.0f; }

	/* --- 공개 변수 (CurrentWeapon) --- */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Weapon")
	TObjectPtr<ASmashWeapon> CurrentWeapon = nullptr;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	float GetDamagePercent() const { return DamagePercent; }

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	float DamagePercent = 0.0f;


	// 머리위 도넛 UI구현부
	// TotalPercent는 전체 누적 수치, Stage는 현재 몇바퀴인지, Alpha는 현재 바퀴에서 차오른 비율 
	UFUNCTION(BlueprintImplementableEvent, Category = "Combat|UI")
	void OnDamageUIUpdated(float TotalPercent, int32 Stage, float Alpha);

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UWidgetComponent> OverheadWidget;
	
// 아이템 사용부 
public:
	UPROPERTY(VisibleAnywhere, Category = "Item Slot")
	class ASmashItem* CurrentItem;
	//아이템 획득
	void AcquireItem(class ASmashItem* NewItem);
	//아이템 사용함수
	void PressItemKey();
protected:
	/* --- 컴포넌트 및 에셋 --- */
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Move;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Look;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Jump;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Sprint;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Fire;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Reload;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Use;

	UPROPERTY(EditAnywhere, Category = "Input")
	float LookSensitivity = 1.0f;

	/* --- 설정값 및 상태 변수 --- */
	UPROPERTY(EditAnywhere, Category = "Movement")
	float WalkSpeed = 500.0f;
	UPROPERTY(EditAnywhere, Category = "Movement")
	float SprintSpeed = 800.0f;

	UPROPERTY(EditAnywhere, Category = "Dash")
	float DoubleTapWindow = 0.22f;
	UPROPERTY(EditAnywhere, Category = "Dash")
	float DashDistance = 650.0f;
	UPROPERTY(EditAnywhere, Category = "Dash")
	float DashDuration = 0.15f;
	UPROPERTY(EditAnywhere, Category = "Dash")
	float DashCoolDown = 0.20f;
	UPROPERTY(EditAnywhere, Category = "Dash")
	float DashControlLock = 0.06f;
	UPROPERTY(EditAnywhere, Category = "Dash")
	int32 MaxAirDashCount = 1;
	UPROPERTY(EditAnywhere, Category = "Dash")
	bool bDisableDashWhileSprinting = true;
	UPROPERTY(EditAnywhere, Category = "Dash")
	float DashEndBlendTime = 0.10f;

	UPROPERTY(EditAnywhere, Category = "Dash|Wall")
	bool bDashStopOnWallHit = true;
	UPROPERTY(EditAnywhere, Category = "Dash|Wall")
	float DashWallKnockbackStrength = 650.0f;
	UPROPERTY(EditAnywhere, Category = "Dash|Wall")
	float DashWallKnockbackUp = 120.0f;
	UPROPERTY(EditAnywhere, Category = "Dash|Wall")
	TSubclassOf<UCameraShakeBase> DashWallHitShakeClass;
	UPROPERTY(EditAnywhere, Category = "Dash|Wall")
	float DashWallHitShakeScale = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Weapon")
	TSubclassOf<ASmashWeapon> WeaponClass;

	/* --- 런타임 변수들 --- */
	bool bSprinting = false;
	bool bDashing = false;
	float DashTimeLeft = 0.0f;
	float DashCooldownLeft = 0.0f;
	float DashControlLockLeft = 0.0f;
	int32 AirDashUsedCount = 0;
	FVector DashDir2D = FVector::ZeroVector;
	float DashSpeed = 0.0f;
	bool bDashStartedOnGround = false;
	TEnumAsByte<EMovementMode> SavedMovementMode = MOVE_Walking;
	float SavedGravityScale = 1.0f;

	bool bDashBlendingOut = false;
	float DashBlendLeft = 0.0f;
	FVector DashBlendStartVel = FVector::ZeroVector;
	FVector DashBlendTargetVel = FVector::ZeroVector;

	float LastTapForward = -9999.f;
	float LastTapBack = -9999.f;
	float LastTapLeft = -9999.f;
	float LastTapRight = -9999.f;

	float HitStunLeft = 0.0f;
	float SavedMaxWalkSpeed = 0.0f;
	bool bHitStunActive = false;
	float SlowLeft = 0.0f;
	float SlowPercentActive = 0.0f;
	float BaseWalkSpeed = 0.0f;
	float BaseSprintSpeed = 0.0f;
};