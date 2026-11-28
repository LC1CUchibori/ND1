// GameManager ブループリントの親クラス（処理の中身はスライドのブループリントと同じ）
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameManagerBase.generated.h"

class UUserWidget;

UCLASS()
class NDPROJECT_API AGameManagerBase : public AActor
{
	GENERATED_BODY()

public:
	AGameManagerBase();

	// 配置されているブロックの数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameManager")
	int32 BlockNum = 0;

	// 壊したブロックの数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameManager")
	int32 BrokenBlockNum = 0;

	// ゲームクリアしたか
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameManager")
	bool IsCleared = false;

	// CreateWidget で作るウィジェット（ブループリントで ClearWidget / GameOverWidget を設定）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameManager|Widget")
	TSubclassOf<UUserWidget> ClearWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameManager|Widget")
	TSubclassOf<UUserWidget> GameOverWidgetClass;

	// BlockNum + 1 → PrintString「AddBlockNum : n」
	UFUNCTION(BlueprintCallable, Category = "GameManager")
	void AddBlockNum();

	// BrokenBlockNum + 1 → PrintString → GetLeftBlockNum → PrintString → 残り0なら ViewClearWidget・IsCleared = true
	UFUNCTION(BlueprintCallable, Category = "GameManager")
	void AddBrokenBlockNum();

	// BlockNum - BrokenBlockNum
	UFUNCTION(BlueprintPure, Category = "GameManager")
	int32 GetLeftBlockNum() const;

	// CreateWidget(ClearWidget) → AddToViewport
	UFUNCTION(BlueprintCallable, Category = "GameManager")
	void ViewClearWidget();

	// CreateWidget(GameOverWidget) → AddToViewport
	UFUNCTION(BlueprintCallable, Category = "GameManager")
	void ViewGameOverWidget();

	// ボールが MissArea に落ちたとき：クリアしていなければ ViewGameOverWidget
	UFUNCTION(BlueprintCallable, Category = "GameManager")
	void MissCount();
};
