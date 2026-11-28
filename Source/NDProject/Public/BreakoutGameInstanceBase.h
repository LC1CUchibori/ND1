// BreakoutGameInstance（GameInstance ブループリント）の親クラス
// レベルをまたいで残りボール数を渡す
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "BreakoutGameInstanceBase.generated.h"

UCLASS()
class NDPROJECT_API UBreakoutGameInstanceBase : public UGameInstance
{
	GENERATED_BODY()

public:
	// 引き継ぐ残りボール数（-1 = まだ値が入っていない）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BreakoutGameInstance")
	int32 LeftBallNum = -1;

	// LeftBallNum >= 0
	UFUNCTION(BlueprintPure, Category = "BreakoutGameInstance")
	bool IsValidBallNum() const { return LeftBallNum >= 0; }
};
