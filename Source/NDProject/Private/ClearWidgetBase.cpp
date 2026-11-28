#include "ClearWidgetBase.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"

namespace
{
	// FloatAnimation のキー（時間, 位置Y）
	const FVector2D FloatKeys[] = { FVector2D(0.0, 0.0), FVector2D(1.0, -50.0), FVector2D(2.0, 10.0) };

	float EvalKeys(float Time)
	{
		for (int32 i = 0; i < UE_ARRAY_COUNT(FloatKeys) - 1; ++i)
		{
			if (Time <= FloatKeys[i + 1].X)
			{
				const float Alpha = (Time - FloatKeys[i].X) / (FloatKeys[i + 1].X - FloatKeys[i].X);
				return FMath::Lerp(FloatKeys[i].Y, FloatKeys[i + 1].Y, Alpha);
			}
		}
		return FloatKeys[UE_ARRAY_COUNT(FloatKeys) - 1].Y;
	}
}

void UClearWidgetBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	// CanvasPanel + Text「GameClear!!」
	UCanvasPanel* Canvas = Cast<UCanvasPanel>(WidgetTree->RootWidget);
	if (!Canvas)
	{
		Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("CanvasPanel"));
		WidgetTree->RootWidget = Canvas;
	}
	ClearText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ClearText"));
	ClearText->SetText(FText::FromString(TEXT("GameClear!!")));
	FSlateFontInfo Font = ClearText->GetFont();
	Font.Size = 200;
	ClearText->SetFont(Font);

	TextSlot = Canvas->AddChildToCanvas(ClearText);
	TextSlot->SetAnchors(FAnchors(0.5f, 0.5f));
	TextSlot->SetPosition(FVector2D(0.0f, 0.0f));
	TextSlot->SetAlignment(FVector2D(0.5f, 0.5f));
	TextSlot->SetAutoSize(true);
}

void UClearWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();
	// Construct → PlayAnimation(FloatAnimation, NumLoopsToPlay = 3)
	PlayFloatAnimation(3);
}

void UClearWidgetBase::PlayFloatAnimation(int32 NumLoopsToPlay)
{
	AnimTime = 0.0f;
	LoopsToPlay = NumLoopsToPlay;
	bPlaying = true;
}

void UClearWidgetBase::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (!bPlaying || !TextSlot)
	{
		return;
	}

	const float Length = FloatKeys[UE_ARRAY_COUNT(FloatKeys) - 1].X;
	AnimTime += InDeltaTime;
	if (AnimTime >= Length * LoopsToPlay)
	{
		bPlaying = false;
		TextSlot->SetPosition(FVector2D(0.0f, EvalKeys(Length)));
		return;
	}
	TextSlot->SetPosition(FVector2D(0.0f, EvalKeys(FMath::Fmod(AnimTime, Length))));
}
