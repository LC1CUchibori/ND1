#include "BreakoutEditorHelpers.h"
#include "Engine/Engine.h"
#include "Engine/Level.h"
#include "Engine/World.h"
#include "Engine/LevelScriptBlueprint.h"

#if WITH_EDITOR
UBlueprint* UBreakoutEditorHelpers::GetLevelScriptBlueprint(UObject* WorldContextObject)
{
	UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull) : nullptr;
	if (!World || !World->PersistentLevel)
	{
		return nullptr;
	}
	return World->PersistentLevel->GetLevelScriptBlueprint(/*bDontCreate=*/false);
}
#endif
