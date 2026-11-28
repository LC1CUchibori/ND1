// Block ブループリントの親クラス（処理の中身はスライドのブループリントと同じ）
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BlockBase.generated.h"

class UStaticMeshComponent;

UCLASS()
class NDPROJECT_API ABlockBase : public AActor
{
	GENERATED_BODY()

public:
	ABlockBase();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Block")
	TObjectPtr<USceneComponent> DefaultSceneRoot;

	// Cube（DefaultSceneRoot の子。スケール X:1, Y:5, Z:1.5）
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Block")
	TObjectPtr<UStaticMeshComponent> Cube;

protected:
	// BeginPlay：GetActorOfClass(GameManager) → AddBlockNum
	virtual void BeginPlay() override;

	// Hit：DestroyActor ＋ GetActorOfClass(GameManager) → AddBrokenBlockNum
	virtual void NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved,
		FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;
};
