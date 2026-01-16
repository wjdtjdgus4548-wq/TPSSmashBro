// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class SmashBroTPS : ModuleRules
{
    public SmashBroTPS(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
                "CoreUObject",
                "Engine",
                "InputCore",
                "EnhancedInput",
                "GameplayCameras",
                "CinematicCamera"
                ,"UMG","Niagara"
            }
        );

        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "GameplayCameras",
                "CinematicCamera"
            }
        );
    }
}