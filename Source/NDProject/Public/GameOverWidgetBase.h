// GameOverWidget（ウィジェットブループリント）の親クラス
// CanvasPanel + Text「GameOverBox」= 「GameOver!」(Font 180, アンカー中央, 位置0/0, Alignment 0.5/0.5, SizeToContent)
// 演習 GameOverAnimation：GameOverBox の ColorAndOpacity 0s=白 → 2.0s=赤 を Construct で再生
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameOverWidgetBase.generated.h"

class UCanvasPanel;
class UTextBlock;

UCLASS()
class NDPROJECT_API UGameOverWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category = "GameOverWidget")
	TObjectPtr<UTextBlock> GameOverBox;

	// 「Push SPACE to Restart」(Font 50, アンカー中央, SizeToContent)
	UPROPERTY(BlueprintReadOnly, Category = "GameOverWidget")
	TObjectPtr<UTextBlock> PushSpaceTextBox;

	UFUNCTION(BlueprintCallable, Category = "GameOverWidget")
	void PlayGameOverAnimation();

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UCanvasPanel* GetOrCreateCanvas();

private:
	float AnimTime = 0.0f;
	bool bPlaying = false;
};
