// エディタでの作業用ヘルパー（Python から呼ぶ。ゲームの動作には関係しない）
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "BreakoutEditorHelpers.generated.h"

UCLASS()
class NDPROJECT_API UBreakoutEditorHelpers : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
#if WITH_EDITOR
	// 今開いているレベルのレベルブループリントを取得（無ければ作る）。エディタの「レベルブループリントを開く」と同じ
	UFUNCTION(BlueprintCallable, Category = "Breakout|Editor", meta = (WorldContext = "WorldContextObject"))
	static UBlueprint* GetLevelScriptBlueprint(UObject* WorldContextObject);
#endif
};
