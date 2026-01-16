// Fill out your copyright notice in the Description page of Project Settings.



#include "Weapon/Bullet/SmashProjectile.h"
#include "SmashCharacter.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ASmashProjectile::ASmashProjectile()
{
	PrimaryActorTick.bCanEverTick = false;

	// 충돌 설정 
	CollisionBox = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	CollisionBox->InitSphereRadius(15.0f);
	CollisionBox->SetCollisionProfileName(TEXT("Projectile")); // 프로젝트 설정에 Projectile 프리셋 없으면 BlockAllDynamic 추천
	CollisionBox->OnComponentHit.AddDynamic(this, &ASmashProjectile::OnHit); // 부딪히면 OnHit 실행해라!

	//플레이어가 못밟게 설정
	SetRootComponent(CollisionBox);

	//메시 설정
	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMesh"));
	ProjectileMesh->SetupAttachment(CollisionBox);
	ProjectileMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision); // 메쉬는 충돌 끔 (구체가 대신 함)

	// 발사체 움직임 설정
	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComp"));
	ProjectileMovementComponent->UpdatedComponent = CollisionBox;
	ProjectileMovementComponent->InitialSpeed = 3000.f; // 총알 속도
	ProjectileMovementComponent->MaxSpeed = 3000.f;
	ProjectileMovementComponent->bRotationFollowsVelocity = true; // 날아가는 방향으로 머리 돌리기
	ProjectileMovementComponent->bShouldBounce = false; // 튕기기 끔
	ProjectileMovementComponent->ProjectileGravityScale = 0.0f; // 중력 0 (레이저처럼 직선으로
}

// Called when the game starts or when spawned
void ASmashProjectile::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("총알 생성됨! (BeginPlay)"));
	SetLifeSpan(3.0f); // 홈런총알의 경우 3초뒤삭제
	if (GetOwner())
	{
		CollisionBox->IgnoreActorWhenMoving(GetOwner(), true);
	}
}

void ASmashProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	FString HitActorName = OtherActor ? OtherActor->GetName() : TEXT("None");
	UE_LOG(LogTemp, Warning, TEXT("총알이 부딪힘! 대상: %s"), *HitActorName);
	//발사한 주인, 그리고 총알 본인 충돌무시
	AActor* MyOwner = GetOwner();
	if (!MyOwner || OtherActor == this || OtherActor == MyOwner)
	{
		UE_LOG(LogTemp, Warning, TEXT("-> 주인이나 나 자신이라서 무시함."));
		return;
	}
	//대미지 주기
	UGameplayStatics::ApplyDamage(OtherActor, Damage, MyOwner->GetInstigatorController(), this, UDamageType::StaticClass());
	// 이펙트 주기
	if (ImpactEffect)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ImpactEffect, GetActorTransform());
	}
	UE_LOG(LogTemp, Error, TEXT("-> 적중! 폭발하고 사라짐."));
	Destroy();
}


