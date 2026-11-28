#include "GameOverWidgetBase.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"

namespace
{
	const float GameOverAnimationLength = 2.0f;
}

UCanvasPanel* UGameOverWidgetBase::GetOrCreateCanvas()
{
	UCanvasPanel* Canvas = Cast<UCanvasPanel>(WidgetTree->RootWidget);
	if (!Canvas)
	{
		Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("CanvasPanel"));
		WidgetTree->RootWidget = Canvas;
	}
	return Canvas;
}

void UGameOverWidgetBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	UCanvasPanel* Canvas = GetOrCreateCanvas();
	GameOverBox = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("GameOverBox"));
	GameOverBox->SetText(FText::FromString(TEXT("GameOver!")));
	FSlateFontInfo Font = GameOverBox->GetFont();
	Font.Size = 180;
	GameOverBox->SetFont(Font);

	UCanvasPanelSlot* BoxSlot = Canvas->AddChildToCanvas(GameOverBox);
	BoxSlot->SetAnchors(FAnchors(0.5f, 0.5f));
	BoxSlot->SetPosition(FVector2D(0.0f, 0.0f));
	BoxSlot->SetAlignment(FVector2D(0.5f, 0.5f));
	BoxSlot->SetAutoSize(true);
}

void UGameOverWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();
	// Construct → PlayAnimation(GameOverAnimation)
	PlayGameOverAnimation();
}

void UGameOverWidgetBase::PlayGameOverAnimation()
{
	AnimTime = 0.0f;
	bPlaying = true;
	if (GameOverBox)
	{
		GameOverBox->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	}
}

void UGameOverWidgetBase::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (!bPlaying || !GameOverBox)
	{
		return;
	}

	// ColorAndOpacity：0s 白 → 2.0s 赤
	AnimTime = FMath::Min(AnimTime + InDeltaTime, GameOverAnimationLength);
	const float Alpha = AnimTime / GameOverAnimationLength;
	GameOverBox->SetColorAndOpacity(FSlateColor(FMath::Lerp(FLinearColor::White, FLinearColor::Red, Alpha)));
	if (AnimTime >= GameOverAnimationLength)
	{
		bPlaying = false;
	}
}
