// ClearWidget（ウィジェットブループリント）の親クラス
// CanvasPanel + Text「GameClear!!」(Font 200, アンカー中央, 位置0/0, Alignment 0.5/0.5, SizeToContent)
// FloatAnimation：位置Y 0.0s=0 → 1.0s=-50 → 2.0s=10 を Construct で 3 回再生
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ClearWidgetBase.generated.h"

class UCanvasPanel;
class UTextBlock;
class UCanvasPanelSlot;

UCLASS()
class NDPROJECT_API UClearWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category = "ClearWidget")
	TObjectPtr<UTextBlock> ClearText;

	// FloatAnimation を再生する（NumLoopsToPlay 回）
	UFUNCTION(BlueprintCallable, Category = "ClearWidget")
	void PlayFloatAnimation(int32 NumLoopsToPlay = 3);

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	UPROPERTY()
	TObjectPtr<UCanvasPanelSlot> TextSlot;

	float AnimTime = 0.0f;
	int32 LoopsToPlay = 0;
	bool bPlaying = false;
};
