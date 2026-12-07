// Copyright (c) Mahabharata project founder. All rights reserved.

using UnrealBuildTool;

public class MahabharataEditorTarget : TargetRules
{
	public MahabharataEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Mahabharata");
	}
}
