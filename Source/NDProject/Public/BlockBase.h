// Block ブループリントの親クラス（処理の中身はスライドのブループリントと同じ）
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BlockBase.generated.h"

class UStaticMeshComponent;
class UTextRenderComponent;
class UMaterialInterface;
class UMaterialInstanceDynamic;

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

	// 耐久値の表示（Text 3, 中央揃え, 黒, WorldSize 150, 位置 X:-51, 回転 Z:180）
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Block")
	TObjectPtr<UTextRenderComponent> TextRender;

	// 耐久値（インスタンス編集可能）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block")
	int32 Hp = 1;

	// Cube に使うマテリアル（BlockMaterial）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block")
	TObjectPtr<UMaterialInterface> BlockMaterial;

	// コンストラクションスクリプトで作る動的マテリアル
	UPROPERTY(BlueprintReadWrite, Category = "Block")
	TObjectPtr<UMaterialInstanceDynamic> MaterialInstance;

	// 耐久値 1〜5 の色
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block")
	TArray<FColor> ColorTable;

	// TextRender に Hp を表示し、ColorTable[Hp-1] の色を BaseColor にセット
	UFUNCTION(BlueprintCallable, Category = "Block")
	void ReloadHp();

protected:
	// コンストラクションスクリプト：CreateDynamicMaterialInstance(Cube, BlockMaterial) → MaterialInstance
	virtual void OnConstruction(const FTransform& Transform) override;

	// BeginPlay：GetActorOfClass(GameManager) → AddBlockNum、ReloadHp
	virtual void BeginPlay() override;

	// Hit：Hp - 1 → ReloadHp → Hp <= 0 なら DestroyActor ＋ AddBrokenBlockNum
	virtual void NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved,
		FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;
};
