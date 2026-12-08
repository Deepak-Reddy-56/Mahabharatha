// Copyright (c) Mahabharata project founder. All rights reserved.

using UnrealBuildTool;

public class Mahabharata : ModuleRules
{
	public Mahabharata(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		// Lets source files include by folder, e.g. #include "Core/MBGameMode.h".
		PublicIncludePaths.Add(ModuleDirectory);

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"DeveloperSettings"
		});
		if (Target.bBuildEditor)
		{
			PrivateDependencyModuleNames.AddRange(new string[]
			{
				"AnimGraph", "AnimationBlueprintLibrary", "AssetTools", "BlueprintGraph", "UnrealEd"
			});
		}

		// Keep dependencies minimal (spec section 5). Add AIModule, NavigationSystem,
		// GameplayTasks and UMG in the milestones that need them.
	}
}
