using UnrealBuildTool;
using System.Collections.Generic;

public class NDProjectEditorTarget : TargetRules
{
	public NDProjectEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
		ExtraModuleNames.Add("NDProject");

		// UE5.4 と新しい MSVC(14.4x) の組み合わせで ConcurrentLinearAllocator.h の __has_feature がエラーになる対策
		bOverrideBuildEnvironment = true;
		GlobalDefinitions.Add("PLATFORM_HAS_ASAN_INCLUDE=0");
	}
}
