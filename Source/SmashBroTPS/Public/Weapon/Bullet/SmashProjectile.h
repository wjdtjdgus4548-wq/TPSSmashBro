// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SmashProjectile.generated.h"


UCLASS()
class SMASHBROTPS_API ASmashProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASmashProjectile();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpuse, const FHitResult& Hit);

public:	
	// 컴포넌트
	//충돌체 공
	UPROPERTY(VisibleAnywhere, Category = "Projectile")
	class USphereComponent* CollisionBox;
	// 무브먼트(날리는 기능)
	UPROPERTY(VisibleAnywhere, Category = "Movement")
	class UProjectileMovementComponent* ProjectileMovementComponent;
	//총알매시 너을곳
	UPROPERTY(VisibleAnywhere, Category = "Visual")
	class UStaticMeshComponent* ProjectileMesh;
	//부딛혔을때 이펙트
	UPROPERTY(EditAnywhere, Category = "Visual")
	class UParticleSystem* ImpactEffect;
	// 데미지
	UPROPERTY(EditAnywhere, Category = "Stats")
	float Damage = 1.5f;

};
