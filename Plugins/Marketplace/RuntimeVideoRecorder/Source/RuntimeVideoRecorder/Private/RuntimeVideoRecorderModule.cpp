// Copyright 2023-2025 Petr Leontev. All Rights Reserved.

#include "RuntimeVideoRecorderModule.h"
#include "Modules/ModuleManager.h"
#include "Interfaces/IPluginManager.h"
#include "Misc/Paths.h"
#if WITH_EDITOR
#include "ISettingsModule.h"
#endif
#include "RuntimeVideoRecorderSettings.h"

#define LOCTEXT_NAMESPACE "FRuntimeVideoRecorderModule"

static FString DllPath;

void FRuntimeVideoRecorderModule::StartupModule()
{
	DllPath = FPaths::Combine(IPluginManager::Get().FindPlugin(TEXT("RuntimeVideoRecorder"))->GetBaseDir(), TEXT("Source/ThirdParty/RuntimeVideoRecorderLibrary/lib/Windows/x64"));
	FPlatformProcess::PushDllDirectory(*DllPath);

#if WITH_EDITOR
	// register settings
	ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings");

	if (SettingsModule != nullptr)
	{
		SettingsModule->RegisterSettings("Project", "Plugins", "RuntimeVideoRecorder",
			INVTEXT("Runtime Video Recorder"),
			INVTEXT("Configure Runtime Video Recorder"),
			GetMutableDefault<URuntimeVideoRecorderSettings>()
		);
	}
#endif
}

void FRuntimeVideoRecorderModule::ShutdownModule()
{
	FPlatformProcess::PopDllDirectory(*DllPath);

#if WITH_EDITOR
	// Unregister settings
	ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings");
	if (SettingsModule != nullptr)
	{
		SettingsModule->UnregisterSettings("Project", "Plugins", "Runtime Video Recorder");
	}
#endif
}



#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FRuntimeVideoRecorderModule, RuntimeVideoRecorder)