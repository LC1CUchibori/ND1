#include "PaddleBase.h"
#include "GameManagerBase.h"
#include "Components/StaticMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/LocalPlayer.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"
#include "HAL/IConsoleManager.h"
#include "EngineUtils.h"

// 録画用の開発機能（既定は無効）。
// breakout.AutoPlay 1 = Paddle が Ball を自動で追いかけ、ボールが無ければ自動で Action（スペース）
// breakout.AutoPlay 2 = 自動で Action し、Paddle は Ball をよける（ボールを落とすところの確認用）
// breakout.AutoPlay 3 = 1球目はよけて落とし、2球目からは追いかける（残りボールの引き継ぎ確認用）
static TAutoConsoleVariable<int32> CVarBreakoutAutoPlay(
	TEXT("breakout.AutoPlay"), 0,
	TEXT("Dev only: 1 = follow, 2 = avoid, 3 = avoid first ball then follow; all with auto Action (default 0 = off)"));

APaddleBase::APaddleBase()
{
	PrimaryActorTick.bCanEverTick = true;

	Cube = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cube"));
	SetRootComponent(Cube);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Cube->SetStaticMesh(CubeMesh.Object);
	}
	Cube->SetRelativeScale3D(FVector(1.0f, 10.0f, 1.0f));
	Cube->SetCollisionProfileName(TEXT("BlockAll"));
}

void APaddleBase::BeginPlay()
{
	Super::BeginPlay();

	// GameManager の参照をセット
	GameManager = Cast<AGameManagerBase>(UGameplayStatics::GetActorOfClass(this, AGameManagerBase::StaticClass()));

	// GetPlayerController → EnhancedInputLocalPlayerSubsystem → AddMappingContext(IMC_InGame)
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (IMC_InGame)
			{
				Subsystem->AddMappingContext(IMC_InGame, 0);
			}
		}
	}
}

void APaddleBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (IA_Move)
		{
			EIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &APaddleBase::OnMoveTriggered);
		}
		if (IA_Action)
		{
			// Triggered ではなく Started（押した瞬間に1回だけ）
			EIC->BindAction(IA_Action, ETriggerEvent::Started, this, &APaddleBase::OnActionStarted);
		}
	}
}

void APaddleBase::OnMoveTriggered(const FInputActionValue& Value)
{
	Move(Value.Get<float>());
}

void APaddleBase::OnActionStarted(const FInputActionValue& Value)
{
	if (GameManager)
	{
		GameManager->Action();
	}
}

void APaddleBase::Move(float ActionValue)
{
	const float DeltaSeconds = UGameplayStatics::GetWorldDeltaSeconds(this);
	const FVector Offset = GetActorRightVector() * ActionValue * Speed * DeltaSeconds;
	SetActorLocation(GetActorLocation() + Offset, /*bSweep=*/true);
}

void APaddleBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// 開発用の自動操作（録画用、既定は無効）
	const int32 AutoPlay = CVarBreakoutAutoPlay.GetValueOnGameThread();
	if (AutoPlay != 0)
	{
		AActor* Target = nullptr;
		double BestZ = TNumericLimits<double>::Max();
		for (TActorIterator<AActor> It(GetWorld()); It; ++It)
		{
			if (It->GetClass()->GetName().StartsWith(TEXT("Ball")) && It->GetActorLocation().Z < BestZ)
			{
				BestZ = It->GetActorLocation().Z;
				Target = *It;
			}
		}
		// ボールが無いとき・クリアしたときは 2 秒ごと（ゲームオーバー中は 4 秒後）にスペースキーと同じ処理
		if (GameManager && (!Target || GameManager->IsCleared))
		{
			AutoActionTimer += DeltaSeconds;
			if (AutoActionTimer >= (GameManager->IsGameOver ? 4.0f : 2.0f))
			{
				AutoActionTimer = 0.0f;
				GameManager->Action();
			}
		}
		else
		{
			AutoActionTimer = 0.0f;
		}
		const bool bAvoid = (AutoPlay == 2) || (AutoPlay == 3 && GameManager && GameManager->LeftBallNum >= 2);
		if (Target && !bAvoid)
		{
			const double Dy = Target->GetActorLocation().Y - GetActorLocation().Y;
			if (FMath::Abs(Dy) > 20.0)
			{
				Move(FMath::Clamp(static_cast<float>(Dy / 100.0), -1.0f, 1.0f));
			}
		}
		else if (Target && bAvoid)
		{
			// Ball と反対側の壁へ逃げる
			Move(Target->GetActorLocation().Y >= 0.0 ? -1.0f : 1.0f);
		}
	}
}
