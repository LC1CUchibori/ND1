#include "BreakoutLevelScriptActor.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

void ABreakoutLevelScriptActor::BeginPlay()
{
	Super::BeginPlay();

	if (UClass* WidgetClass = GameInformationClass.LoadSynchronous())
	{
		if (UUserWidget* Widget = CreateWidget<UUserWidget>(UGameplayStatics::GetPlayerController(this, 0), WidgetClass))
		{
			Widget->AddToViewport();
		}
	}
}
