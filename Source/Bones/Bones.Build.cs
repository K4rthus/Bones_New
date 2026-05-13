// Fill out your copyright notice in the Description page of Project Settings.

using System.IO;
using UnrealBuildTool;

public class Bones : ModuleRules
{
	public Bones(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore",
			"Landscape",
			"RenderCore",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"NavigationSystem",
			"Json",
			"JsonUtilities",
			"SlateCore",
			"UMG"
		});
		
		PrivateDependencyModuleNames.AddRange(new string[] {
			"Landscape",
			"ProceduralMeshComponent"
		});
		
		if (Target.Type == TargetRules.TargetType.Editor)
		{
			PublicDependencyModuleNames.Add("UnrealEd");
			PublicDependencyModuleNames.Add("LandscapeEditor");
			PrivateDependencyModuleNames.Add("UnrealEd");
			PrivateDependencyModuleNames.Add("LandscapeEditor");
			
			PublicDependencyModuleNames.Add("PCG");
			PrivateDependencyModuleNames.Add("PCG");
		}
		
		PublicDependencyModuleNames.AddRange(new string[] { "StateTreeModule" });
		PrivateIncludePathModuleNames.AddRange(new string[] { "StateTreeModule" });
	}
}