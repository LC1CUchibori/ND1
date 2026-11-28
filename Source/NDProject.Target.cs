using UnrealBuildTool;
using System.Collections.Generic;

public class NDProjectTarget : TargetRules
{
	public NDProjectTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
		ExtraModuleNames.Add("NDProject");

		// UE5.4 と新しい MSVC(14.4x) の組み合わせで ConcurrentLinearAllocator.h の __has_feature がエラーになる対策
		bOverrideBuildEnvironment = true;
		GlobalDefinitions.Add("PLATFORM_HAS_ASAN_INCLUDE=0");
	}
}
