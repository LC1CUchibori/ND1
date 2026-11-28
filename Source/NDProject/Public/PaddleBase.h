// Paddle ブループリントの親クラス（処理の中身はスライドのブループリントと同じ）
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "PaddleBase.generated.h"

class UStaticMeshComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

UCLASS()
class NDPROJECT_API APaddleBase : public APawn
{
	GENERATED_BODY()

public:
	APaddleBase();

	// Cube（ルートコンポーネント）
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Paddle")
	TObjectPtr<UStaticMeshComponent> Cube;

	// 移動速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paddle")
	float Speed = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputMappingContext> IMC_InGame;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> IA_Move;

	// スペースキー（Digital(bool)）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> IA_Action;

	// BeginPlay で GetActorOfClass(GameManager) をセット
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Paddle")
	TObjectPtr<class AGameManagerBase> GameManager;

	// IA_Move の Triggered：VectorRight × ActionValue × Speed × GetWorldDeltaSeconds + GetActorLocation → SetActorLocation(Sweep)
	UFUNCTION(BlueprintCallable, Category = "Paddle")
	void Move(float ActionValue);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
	void OnMoveTriggered(const FInputActionValue& Value);

	// IA_Action の Started → GameManager.Action
	void OnActionStarted(const FInputActionValue& Value);

	// 録画用の自動発射タイマー
	float AutoActionTimer = 0.0f;
};
