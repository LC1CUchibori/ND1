#include "GameManagerBase.h"
#include "BreakoutGameInstanceBase.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

AGameManagerBase::AGameManagerBase()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
}

void AGameManagerBase::BeginPlay()
{
	Super::BeginPlay();

	// 前のレベルから残りボール数を引き継ぐ
	if (UBreakoutGameInstanceBase* GameInstance = Cast<UBreakoutGameInstanceBase>(UGameplayStatics::GetGameInstance(this)))
	{
		if (GameInstance->IsValidBallNum())
		{
			LeftBallNum = GameInstance->LeftBallNum;
		}
	}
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
	IsBallSpawned = false;

	if ((LeftBallNum <= 0) && !IsCleared)
	{
		ViewGameOverWidget();
		IsGameOver = true;
	}
}

void AGameManagerBase::SpawnBall()
{
	if ((LeftBallNum > 0) && !IsBallSpawned)
	{
		if (SpawnLocationActor && BallClass)
		{
			// MakeTransform(SpawnLocationActor の位置, 回転 0, スケール 1)
			const FTransform SpawnTransform(FRotator::ZeroRotator, SpawnLocationActor->GetActorLocation(), FVector::OneVector);
			GetWorld()->SpawnActor<AActor>(BallClass, SpawnTransform);
			IsBallSpawned = true;
			LeftBallNum = LeftBallNum - 1;
		}
	}
}

void AGameManagerBase::Action()
{
	if (IsGameOver)
	{
		LevelReset();
	}
	else if (IsCleared)
	{
		OpenNextLevel();
	}
	else
	{
		SpawnBall();
	}
}

int32 AGameManagerBase::GetLeftBallNum() const
{
	return LeftBallNum;
}

void AGameManagerBase::OpenNextLevel()
{
	if (UBreakoutGameInstanceBase* GameInstance = Cast<UBreakoutGameInstanceBase>(UGameplayStatics::GetGameInstance(this)))
	{
		// クリアした時点で出ているボールの分を戻す
		GameInstance->LeftBallNum = LeftBallNum + 1;
	}
	UGameplayStatics::OpenLevel(this, NextLevelName);
}

void AGameManagerBase::LevelReset()
{
	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
}
