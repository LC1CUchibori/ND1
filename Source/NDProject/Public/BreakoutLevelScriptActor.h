// レベルブループリント（Level1）の親クラス
// BeginPlay → CreateWidget(GameInformation) → AddToViewport
#pragma once

#include "CoreMinimal.h"
#include "Engine/LevelScriptActor.h"
#include "BreakoutLevelScriptActor.generated.h"

class UUserWidget;

UCLASS()
class NDPROJECT_API ABreakoutLevelScriptActor : public ALevelScriptActor
{
	GENERATED_BODY()

public:
	// 表示するウィジェット（GameInformation）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Breakout")
	TSoftClassPtr<UUserWidget> GameInformationClass = TSoftClassPtr<UUserWidget>(FSoftObjectPath(TEXT("/Game/Widgets/GameInformation.GameInformation_C")));

protected:
	virtual void BeginPlay() override;
};
