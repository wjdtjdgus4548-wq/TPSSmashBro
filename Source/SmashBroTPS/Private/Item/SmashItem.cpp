// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/SmashItem.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "SmashCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Item/SmashItemSpawner.h"
// Sets default values
ASmashItem::ASmashItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//물리 충돌체
	MainCollider = CreateDefaultSubobject<USphereComponent>(TEXT("MainCollider"));
	MainCollider->InitSphereRadius(40.0f);
	MainCollider->SetCollisionProfileName(TEXT("PhysicsActor")); //물리적용 키기
	MainCollider->SetSimulatePhysics(true);// 물리엔진 적용
	MainCollider->SetMassScale(NAME_None, 0.2f); // 무게 줄이기
	MainCollider->SetLinearDamping(0.5f);//너무 미끄러지지 않게
	MainCollider->SetAngularDamping(0.5f);//너무 미친듯이 구르지 않게 
	SetRootComponent(MainCollider);

	//겉 껍다구
	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMesh"));
	ItemMesh->SetupAttachment(MainCollider);
	ItemMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	//살짝 띄어둠
	ItemMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 30.0f));

	//자석 범위
	MagnetSphere = CreateDefaultSubobject<USphereComponent>(TEXT("MagnetSphere"));
	MagnetSphere->SetupAttachment(MainCollider);
	MagnetSphere->InitSphereRadius(300.0f);
	MagnetSphere->OnComponentBeginOverlap.AddDynamic(this, &ASmashItem::OnMagnetOverlap);

	// 자동회전
	RotatingMovement = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("RotatingMovement"));
	RotatingMovement->RotationRate = FRotator(0.0f, 90.0f, 0.0f); // 1초에 90도 회전 y 축

}



// Called when the game starts or when spawned
void ASmashItem::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASmashItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//보빙 (둥실둥실효과)
	RunningTime += DeltaTime;
	//Sin함수 : -1 ~ 1 사이를 왔다리 갔다리
	float DeltaHeight = FMath::Sin(RunningTime * BobSpeed) * BobAmplitude;

	//물리적인 위치말고 껍데기만 위아래로
	ItemMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 30.0f + DeltaHeight));

	//자석 효과
	if (TargetCharacter)
	{
		//자석모드로 빨려들어갈때는 물리 끄기
		MainCollider->SetSimulatePhysics(false);

		FVector CurrentLoc = GetActorLocation();
		FVector TargetLoc = TargetCharacter->GetActorLocation();

		//부드럽게 빨려들오가기 설정
		FVector NewLoc = FMath::VInterpConstantTo(CurrentLoc, TargetLoc, DeltaTime, MagnetSpeed);
		SetActorLocation(NewLoc);

		if (FVector::Dist(CurrentLoc, TargetLoc) < 50.0f)
		{
			TargetCharacter->AcquireItem(this);
			TargetCharacter = nullptr;
			Destroy();
		}
	}

}

void ASmashItem::OnMagnetOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (TargetCharacter) return;
	ASmashCharacter* Char = Cast<ASmashCharacter>(OtherActor);
	//캐릭터이고 빈손일떄
	if (Char && Char->CurrentItem == nullptr)
	{
		TargetCharacter = Char;
	}
}

void ASmashItem::AcquireItem(ASmashCharacter* Character)
{
}

void ASmashItem::Use(ASmashCharacter* User)
{
	UE_LOG(LogTemp, Warning, TEXT("기본아이템 사용됨"));
}