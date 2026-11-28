// Ball ブループリントの親クラス（処理の中身はスライドのブループリントと同じ）
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BallBase.generated.h"

class UStaticMeshComponent;
class USoundBase;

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

	// 当たったときの SE（Breakout_SE_Knock）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ball")
	TObjectPtr<USoundBase> KnockSound;

protected:
	virtual void BeginPlay() override;

	// Sphere の OnComponentBeginOverlap：ComponentHasTag(OtherComp, "MissArea") なら GameManager.MissCount → DestroyActor
	UFUNCTION()
	void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	// Tick：Normalize(Direction) × Speed × GetWorldDeltaSeconds + GetActorLocation → SetActorLocation(Sweep)
	virtual void Tick(float DeltaSeconds) override;

	// Hit イベント：Direction = MirrorVectorByNormal(Direction, HitNormal) → PlaySound2D(Breakout_SE_Knock)
	virtual void NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved,
		FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;
};
