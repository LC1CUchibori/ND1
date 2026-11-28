#include "PaddleBase.h"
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

// 録画用の開発機能（既定は無効）。breakout.AutoPlay 1 で Paddle が Ball を自動で追いかける
static TAutoConsoleVariable<int32> CVarBreakoutAutoPlay(
	TEXT("breakout.AutoPlay"), 0,
	TEXT("Dev only: 1 = Paddle follows the Ball automatically (default 0 = off)"));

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
	}
}

void APaddleBase::OnMoveTriggered(const FInputActionValue& Value)
{
	Move(Value.Get<float>());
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
	if (CVarBreakoutAutoPlay.GetValueOnGameThread() != 0)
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
		if (Target)
		{
			const double Dy = Target->GetActorLocation().Y - GetActorLocation().Y;
			if (FMath::Abs(Dy) > 20.0)
			{
				Move(FMath::Clamp(static_cast<float>(Dy / 100.0), -1.0f, 1.0f));
			}
		}
	}
}
