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

#if WITH_EDITOR
#include "Sound/SoundCue.h"
#include "Sound/SoundNodeLooping.h"
#include "Sound/SoundNodeWavePlayer.h"

bool UBreakoutEditorHelpers::SetupLoopingSoundCue(USoundCue* SoundCue, USoundWave* SoundWave)
{
	if (!SoundCue)
	{
		return false;
	}
	if (SoundCue->FirstNode && SoundCue->FirstNode->IsA<USoundNodeLooping>())
	{
		return true; // もう入っている
	}

	SoundCue->Modify();
	USoundNode* WavePlayer = SoundCue->FirstNode;
	if (!WavePlayer)
	{
		if (!SoundWave)
		{
			return false;
		}
		USoundNodeWavePlayer* NewWavePlayer = SoundCue->ConstructSoundNode<USoundNodeWavePlayer>();
		NewWavePlayer->SetSoundWave(SoundWave);
		WavePlayer = NewWavePlayer;
	}
	USoundNodeLooping* Looping = SoundCue->ConstructSoundNode<USoundNodeLooping>();
	Looping->CreateStartingConnectors();
	Looping->ChildNodes[0] = WavePlayer;
	SoundCue->FirstNode = Looping;
	SoundCue->LinkGraphNodesFromSoundNodes();
	SoundCue->PostEditChange();
	SoundCue->MarkPackageDirty();
	return true;
}
#endif
