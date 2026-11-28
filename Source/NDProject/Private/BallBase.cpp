#include "BallBase.h"
#include "GameManagerBase.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "UObject/ConstructorHelpers.h"

ABallBase::ABallBase()
{
	PrimaryActorTick.bCanEverTick = true;

	Sphere = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Sphere"));
	SetRootComponent(Sphere);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMesh.Succeeded())
	{
		Sphere->SetStaticMesh(SphereMesh.Object);
	}
	Sphere->SetMobility(EComponentMobility::Movable);
	Sphere->SetCollisionProfileName(TEXT("BlockAll"));
	Sphere->SetGenerateOverlapEvents(true);
}

void ABallBase::BeginPlay()
{
	Super::BeginPlay();
	Sphere->OnComponentBeginOverlap.AddDynamic(this, &ABallBase::OnSphereBeginOverlap);
}

void ABallBase::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherComp && OtherComp->ComponentHasTag(TEXT("MissArea")))
	{
		if (AGameManagerBase* GameManager = Cast<AGameManagerBase>(UGameplayStatics::GetActorOfClass(this, AGameManagerBase::StaticClass())))
		{
			GameManager->MissCount();
		}
		Destroy();
	}
}

void ABallBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const FVector Velocity = UKismetMathLibrary::Normal(Direction) * Speed * UGameplayStatics::GetWorldDeltaSeconds(this);
	SetActorLocation(GetActorLocation() + Velocity, /*bSweep=*/true);
}

void ABallBase::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved,
	FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);

	Direction = UKismetMathLibrary::MirrorVectorByNormal(Direction, HitNormal);

	// Hit の最後に SE
	if (KnockSound)
	{
		UGameplayStatics::PlaySound2D(this, KnockSound);
	}
}
