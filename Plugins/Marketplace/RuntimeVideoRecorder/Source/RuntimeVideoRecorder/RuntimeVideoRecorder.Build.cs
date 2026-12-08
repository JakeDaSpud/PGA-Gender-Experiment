// Copyright 2023-2025 Petr Leontev. All Rights Reserved.

using System;
using System.IO;
using System.Collections.Generic;
// using EpicGames.Core;

namespace UnrealBuildTool.Rules
{
	public class RuntimeVideoRecorder : ModuleRules
	{
		public RuntimeVideoRecorder(ReadOnlyTargetRules Target) : base(Target)
		{
			if (Target.Version.MajorVersion == 5)
			{
                if (Target.Version.MinorVersion < 3)
				{
					bEnforceIWYU = true;
				}
				else
				{
                    IWYUSupport = IWYUSupport.Full;
                }
            }

            PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

			var EngineDir = Path.GetFullPath(Target.RelativeEnginePath);

			PrivateIncludePaths.AddRange(new string[] {
				Path.Combine(EngineDir, "Source/Runtime/Renderer/Private"),
			});

            PublicDependencyModuleNames.AddRange(
				new string[]
				{
					"Core",
					"CoreUObject",
					"Engine",
					"Projects",
					"Slate",
					"SlateCore",
					"ApplicationCore",
					// ... add other public dependencies that you statically link with here ...
				}
				);

			PrivateDependencyModuleNames.AddRange(
				new string[]
				{
					"RHI",
					"RenderCore",
					"Renderer",
                    "SignalProcessing",
					"ImageCore",
                    "libOpus",
					"AudioMixer",
					"AudioMixerCore",
					"CinematicCamera",
					"GameplayMediaEncoder"
                }
			);

			// Set to true if you want to link software encoder

            if (Target.Platform == UnrealTargetPlatform.Android)
            {
                PrivateDependencyModuleNames.AddRange(
					new string[]
					{
						"Launch"
					}
				);
            }

            if (Target.bBuildEditor)
			{
                PublicDependencyModuleNames.AddRange(
					new string[]
					{
						"UnrealEd",
						"Settings"
						// ... add other public dependencies that you statically link with here ...
					}
                );
            }

            AddEngineThirdPartyPrivateStaticDependencies(Target, "libOpus");
		}
	}
}
