#include "GameInformationBase.h"
#include "GameManagerBase.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void UGameInformationBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	UCanvasPanel* Canvas = Cast<UCanvasPanel>(WidgetTree->RootWidget);
	if (!Canvas)
	{
		Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("CanvasPanel"));
		WidgetTree->RootWidget = Canvas;
	}

	LeftBallTextBox = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("LeftBallTextBox"));
	FSlateFontInfo Font = LeftBallTextBox->GetFont();
	Font.Size = 40;
	LeftBallTextBox->SetFont(Font);

	// 左上に表示
	UCanvasPanelSlot* TextSlot = Canvas->AddChildToCanvas(LeftBallTextBox);
	TextSlot->SetAnchors(FAnchors(0.0f, 0.0f));
	TextSlot->SetPosition(FVector2D(40.0f, 40.0f));
	TextSlot->SetAutoSize(true);

	// Text をバインド（デザイナーの「バインド」と同じ：毎フレーム GetLeftBallText の値が表示される）
	LeftBallTextBox->TextDelegate.BindUFunction(this, GET_FUNCTION_NAME_CHECKED(UGameInformationBase, GetLeftBallText));
	LeftBallTextBox->SynchronizeProperties();
}

FText UGameInformationBase::GetLeftBallText() const
{
	int32 LeftBallNum = 0;
	if (const AGameManagerBase* GameManager = Cast<AGameManagerBase>(UGameplayStatics::GetActorOfClass(this, AGameManagerBase::StaticClass())))
	{
		LeftBallNum = GameManager->GetLeftBallNum();
	}
	return FText::FromString(FString(TEXT("LeftBall : ")).Append(FString::FromInt(LeftBallNum)));
}
