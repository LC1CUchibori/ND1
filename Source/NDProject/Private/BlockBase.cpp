#include "BlockBase.h"
#include "GameManagerBase.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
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
}

void ABlockBase::BeginPlay()
{
	Super::BeginPlay();

	if (AGameManagerBase* GameManager = Cast<AGameManagerBase>(UGameplayStatics::GetActorOfClass(this, AGameManagerBase::StaticClass())))
	{
		GameManager->AddBlockNum();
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
	Destroy();

	if (AGameManagerBase* GameManager = Cast<AGameManagerBase>(UGameplayStatics::GetActorOfClass(this, AGameManagerBase::StaticClass())))
	{
		GameManager->AddBrokenBlockNum();
	}
}
