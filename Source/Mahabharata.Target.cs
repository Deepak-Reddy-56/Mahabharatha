// Copyright (c) Mahabharata project founder. All rights reserved.

using UnrealBuildTool;

public class MahabharataTarget : TargetRules
{
	public MahabharataTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Mahabharata");
	}
}
