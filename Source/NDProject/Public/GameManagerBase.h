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

	// ボールが MissArea に落ちたとき：IsBallSpawned = false、残りボール 0 かつ未クリアなら ViewGameOverWidget・IsGameOver = true
	UFUNCTION(BlueprintCallable, Category = "GameManager")
	void MissCount();

	// ---- 01_03 ボールのリスポーン・残数管理 ----

	// ボールを出す位置（レベル上の RespawnLocationActor を設定する。インスタンス編集可能）
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "GameManager|Ball")
	TObjectPtr<AActor> SpawnLocationActor;

	// SpawnActor するクラス（ブループリントで Ball を設定）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameManager|Ball")
	TSubclassOf<AActor> BallClass;

	// ボールが出ているか
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameManager|Ball")
	bool IsBallSpawned = false;

	// 残りボール数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameManager|Ball")
	int32 LeftBallNum = 3;

	// ゲームオーバーになったか
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameManager")
	bool IsGameOver = false;

	// (LeftBallNum > 0) AND (NOT IsBallSpawned) なら SpawnLocationActor の位置に Ball を SpawnActor、IsBallSpawned = true、LeftBallNum - 1
	UFUNCTION(BlueprintCallable, Category = "GameManager")
	void SpawnBall();

	// スペースキーで呼ばれる：IsGameOver なら LevelReset、IsCleared なら OpenNextLevel、どちらでもなければ SpawnBall
	UFUNCTION(BlueprintCallable, Category = "GameManager")
	void Action();

	UFUNCTION(BlueprintPure, Category = "GameManager")
	int32 GetLeftBallNum() const;

	// OpenLevel(by Name, GetCurrentLevelName)
	UFUNCTION(BlueprintCallable, Category = "GameManager")
	void LevelReset();

	// ---- 01_04 レベル切り替え ----

	// 次に開くレベル名（インスタンス編集可能）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameManager|Level")
	FName NextLevelName;

	// GameInstance.LeftBallNum = LeftBallNum + 1 → OpenLevel(NextLevelName)
	UFUNCTION(BlueprintCallable, Category = "GameManager")
	void OpenNextLevel();

protected:
	// GetGameInstance → Cast(BreakoutGameInstance) → IsValidBallNum なら LeftBallNum を引き継ぐ
	virtual void BeginPlay() override;
};
