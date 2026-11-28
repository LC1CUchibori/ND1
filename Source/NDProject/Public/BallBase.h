// Ball ブループリントの親クラス（処理の中身はスライドのブループリントと同じ）
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BallBase.generated.h"

class UStaticMeshComponent;

UCLASS()
class NDPROJECT_API ABallBase : public AActor
{
	GENERATED_BODY()

public:
	ABallBase();

	// Sphere（ルートコンポーネント、ムーバブル）
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ball")
	TObjectPtr<UStaticMeshComponent> Sphere;

	// 進む向き
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ball")
	FVector Direction = FVector(0.0f, 1.0f, 1.0f);

	// 速さ
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ball")
	float Speed = 1000.0f;

protected:
	// Tick：Normalize(Direction) × Speed × GetWorldDeltaSeconds + GetActorLocation → SetActorLocation(Sweep)
	virtual void Tick(float DeltaSeconds) override;

	// Hit イベント：Direction = MirrorVectorByNormal(Direction, HitNormal)
	virtual void NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved,
		FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;
};
