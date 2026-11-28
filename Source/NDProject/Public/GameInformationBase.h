// GameInformation（ウィジェットブループリント）の親クラス
// CanvasPanel + Text「LeftBallTextBox」（左上）。Text をバインドして「LeftBall : n」を表示する
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameInformationBase.generated.h"

class UTextBlock;

UCLASS()
class NDPROJECT_API UGameInformationBase : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category = "GameInformation")
	TObjectPtr<UTextBlock> LeftBallTextBox;

	// Text のバインド関数：GetActorOfClass(GameManager) → GetLeftBallNum → Append("LeftBall : ", n)
	UFUNCTION(BlueprintPure, Category = "GameInformation")
	FText GetLeftBallText() const;

protected:
	virtual void NativeOnInitialized() override;
};
