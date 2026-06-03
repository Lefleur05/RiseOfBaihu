// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using UnrealBuildTool.Rules;

public class BaihuProd : ModuleRules
{
	public BaihuProd(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"UMG",
			"OnlineSubsystem",
			"OnlineSubsystemSteam",
			"Steamworks",
			"OnlineSubsystemUtils",
			"AIModule",
			"Niagara",
			"CinematicCamera",
			"LevelSequence",
			"MovieSceneTracks",
			"MovieScene",
			"HTTP",
			"Json",
			"JsonUtilities",
			"NavigationSystem",
			"ProceduralMeshComponent",
			"ApplicationCore",
			"RenderCore",
			"RHI",
			"Slate",
			"SlateCore",
			"MoviePlayer"
		});

		PrivateDependencyModuleNames.AddRange(new string[] {  });

		//DynamicallyLoadedModuleNames.Add("OnlineSubsystemSteam");

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
