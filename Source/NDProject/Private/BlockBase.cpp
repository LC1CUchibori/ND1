#include "BlockBase.h"
#include "GameManagerBase.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

ABlockBase::ABlockBase()
{
	PrimaryActorTick.bCanEverTick = false;

	DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
	SetRootComponent(DefaultSceneRoot);

	Cube = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cube"));
	Cube->SetupAttachment(DefaultSceneRoot);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Cube->SetStaticMesh(CubeMesh.Object);
	}
	Cube->SetRelativeScale3D(FVector(1.0f, 5.0f, 1.5f));
	Cube->SetCollisionProfileName(TEXT("BlockAll"));

	TextRender = CreateDefaultSubobject<UTextRenderComponent>(TEXT("TextRender"));
	TextRender->SetupAttachment(DefaultSceneRoot);
	TextRender->SetText(FText::FromString(TEXT("3")));
	TextRender->SetHorizontalAlignment(EHTA_Center);
	TextRender->SetVerticalAlignment(EVRTA_TextCenter);
	TextRender->SetTextRenderColor(FColor::Black);
	TextRender->SetWorldSize(150.0f);
	TextRender->SetRelativeLocation(FVector(-51.0f, 0.0f, 0.0f));
	TextRender->SetRelativeRotation(FRotator(0.0f, 180.0f, 0.0f));
	TextRender->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// 耐久値 1〜5 の色
	ColorTable = {
		FColor(255, 255, 255), // 1 白
		FColor(255, 230, 80),  // 2 黄
		FColor(255, 150, 40),  // 3 オレンジ
		FColor(240, 70, 70),   // 4 赤
		FColor(170, 90, 230),  // 5 紫
	};
}

void ABlockBase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	// CreateDynamicMaterialInstance(Cube, BlockMaterial) → MaterialInstance にセット
	if (BlockMaterial)
	{
		MaterialInstance = Cube->CreateDynamicMaterialInstance(0, BlockMaterial);
	}
	// エディタ上でも Hp の数字と色が分かるように
	ReloadHp();
}

void ABlockBase::BeginPlay()
{
	Super::BeginPlay();

	if (AGameManagerBase* GameManager = Cast<AGameManagerBase>(UGameplayStatics::GetActorOfClass(this, AGameManagerBase::StaticClass())))
	{
		GameManager->AddBlockNum();
	}
	ReloadHp();
}

void ABlockBase::ReloadHp()
{
	TextRender->SetText(FText::AsNumber(Hp));

	if (ColorTable.IsValidIndex(Hp - 1) && MaterialInstance)
	{
		MaterialInstance->SetVectorParameterValue(TEXT("BaseColor"), FLinearColor(ColorTable[Hp - 1]));
	}
}

void ABlockBase::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved,
	FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);

	if (IsActorBeingDestroyed())
	{
		return;
	}

	Hp = Hp - 1;
	ReloadHp();

	if (Hp <= 0)
	{
		Destroy();

		if (AGameManagerBase* GameManager = Cast<AGameManagerBase>(UGameplayStatics::GetActorOfClass(this, AGameManagerBase::StaticClass())))
		{
			GameManager->AddBrokenBlockNum();
		}
	}
}
