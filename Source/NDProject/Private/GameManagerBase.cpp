#include "GameManagerBase.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

AGameManagerBase::AGameManagerBase()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
}

void AGameManagerBase::AddBlockNum()
{
	BlockNum = BlockNum + 1;
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("AddBlockNum : %d"), BlockNum));
}

void AGameManagerBase::AddBrokenBlockNum()
{
	BrokenBlockNum = BrokenBlockNum + 1;
	// TextColor は濃い青
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("BrokenBlockNum : %d"), BrokenBlockNum), true, true, FLinearColor(0.0f, 0.0f, 0.5f));

	const int32 LeftBlockNum = GetLeftBlockNum();
	UKismetSystemLibrary::PrintString(this, FString::Printf(TEXT("LeftBlockNum : %d"), LeftBlockNum));

	if (LeftBlockNum == 0)
	{
		ViewClearWidget();
		IsCleared = true;
	}
}

int32 AGameManagerBase::GetLeftBlockNum() const
{
	return BlockNum - BrokenBlockNum;
}

void AGameManagerBase::ViewClearWidget()
{
	if (UUserWidget* Widget = CreateWidget<UUserWidget>(UGameplayStatics::GetPlayerController(this, 0), ClearWidgetClass))
	{
		Widget->AddToViewport();
	}
}

void AGameManagerBase::ViewGameOverWidget()
{
	if (UUserWidget* Widget = CreateWidget<UUserWidget>(UGameplayStatics::GetPlayerController(this, 0), GameOverWidgetClass))
	{
		Widget->AddToViewport();
	}
}

void AGameManagerBase::MissCount()
{
	if (!IsCleared)
	{
		ViewGameOverWidget();
	}
}
