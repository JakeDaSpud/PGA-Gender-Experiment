// Copyright 2023-2025 Petr Leontev. All Rights Reserved.

#include "RuntimeVideoRecorder.h"
#include "Async/Async.h"
#include "Misc/FileHelper.h"
#include "Misc/ScopeLock.h"
#include "UnrealClient.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "GenericPlatform/GenericPlatformDriver.h"

#include "IRuntimeEncoder.h"

#include "RuntimeVideoRecorderSettings.h"

#include "PlatformFeatures.h"
#include "VideoRecordingSystem.h"

#if WITH_EDITOR
#include "Editor.h"
#endif

DEFINE_LOG_CATEGORY_STATIC(LogRuntimeVideoRecorder, Log, Log);

static const FString PLUGIN_DOWNLOAD_LINK = TEXT("https://unrealsolutions.com?utm_source=fab&utm_medium=marketplace");

inline void LogDemoDescription()
{
	UE_LOG(LogRuntimeVideoRecorder, Warning, TEXT("This is free DEMO version of Runtime Video Recorder!"));
	UE_LOG(LogRuntimeVideoRecorder, Warning, TEXT("You can record what you see i.e. viewport!"));
	UE_LOG(LogRuntimeVideoRecorder, Warning, TEXT("For advanced features i.e. Hardware acceleration, Camera/RenderTarget recording, Audio recording etc."));
	UE_LOG(LogRuntimeVideoRecorder, Warning, TEXT("Please Download the full version here: %s"), *PLUGIN_DOWNLOAD_LINK);
}

inline void LogDownloadLink()
{
	UE_LOG(LogRuntimeVideoRecorder, Warning, TEXT("Please download the full version to try this feature: %s"), *PLUGIN_DOWNLOAD_LINK);
	UE_LOG(LogRuntimeVideoRecorder, Warning, TEXT("Please download the full version to try this feature: %s"), *PLUGIN_DOWNLOAD_LINK);
	UE_LOG(LogRuntimeVideoRecorder, Warning, TEXT("Please download the full version to try this feature: %s"), *PLUGIN_DOWNLOAD_LINK);
}

constexpr ESPMode SPMode = ESPMode::ThreadSafe;

bool URuntimeVideoRecorder::StartRecording(
	const FString& OutFilename,
	int32 TargetFPS,
	int32 Width, int32 Height,
	int32 VideoBitrate,
	ERuntimeEncoderProfile VideoProfile,
	ERuntimeEncoderRCMode RCMode,
	bool bFrameRateIndependent,
	bool bAllowManualCaptureOnly,
	bool bEnableAudioRecording,
	float LastSecondsToRecord
)
{
	IVideoRecordingSystem* VideoRecordingSubsystem = IPlatformFeaturesModule::Get().GetVideoRecordingSystem();

	FVideoRecordingParameters RecordingParams;
	RecordingParams.bAutoStart = true;
	RecordingParams.RecordingLengthSeconds = 60 * 10;
	
	return VideoRecordingSubsystem->NewRecording(*OutFilename, RecordingParams);
}

bool URuntimeVideoRecorder::StartRecordingRenderTarget(
	UTextureRenderTarget2D* RenderTarget,
	const FString& OutFilename,
	int32 TargetFPS,
	int32 Width, int32 Height,
	int32 VideoBitrate,
	ERuntimeEncoderProfile VideoProfile,
	ERuntimeEncoderRCMode RCMode,
	bool bFrameRateIndependent,
	bool bAllowManualCaptureOnly,
	bool bEnableAudioRecording,
	float LastSecondsToRecord
)
{
	LogDownloadLink();
	return false;
}

bool URuntimeVideoRecorder::StartRecordingCamera(
	UCameraComponent* Camera,
	const FString& OutFilename,
	int32 TargetFPS /*= -1*/,
	int32 Width /*= -1*/,
	int32 Height /*= -1*/,
	int32 VideoBitrate /*= -1*/,
	ERuntimeEncoderProfile VideoProfile /*= ERuntimeEncoderProfile::Profile_Main*/,
	ERuntimeEncoderRCMode RCMode /*= ERuntimeEncoderRCMode::RC_Quality*/,
	bool bFrameRateIndependent /*= false*/,
	bool bAllowManualCaptureOnly /*= false*/,
	bool bEnableAudioRecording /*= false */,
	float LastSecondsToRecord /*= -1 */
)
{
	LogDownloadLink();
	return false;
}

bool URuntimeVideoRecorder::StartRecordingCineCamera(
	UCineCameraComponent* Camera,
	const FString& OutFilename,
	int32 TargetFPS /*= -1*/,
	int32 Width /*= -1*/,
	int32 Height /*= -1*/,
	int32 VideoBitrate /*= -1*/,
	ERuntimeEncoderProfile VideoProfile /*= ERuntimeEncoderProfile::Profile_Main*/,
	ERuntimeEncoderRCMode RCMode /*= ERuntimeEncoderRCMode::RC_Quality*/,
	bool bFrameRateIndependent /*= false*/,
	bool bAllowManualCaptureOnly /*= false*/,
	bool bEnableAudioRecording /*= false */,
	float LastSecondsToRecord /*= -1 */
)
{
	LogDownloadLink();
	return false;
}

bool URuntimeVideoRecorder::CaptureSingleFrame()
{
	LogDownloadLink();
	return false;
}

bool URuntimeVideoRecorder::IsRecordingInProgress() const
{
	LogDownloadLink();
	return false;
}


void URuntimeVideoRecorder::StopRecording(FLatentActionInfo LatentInfo, UObject* WorldContextObject)
{
	IVideoRecordingSystem* VideoRecordingSubsystem = IPlatformFeaturesModule::Get().GetVideoRecordingSystem();
	VideoRecordingSubsystem->FinalizeRecording(true, INVTEXT("Recording"), INVTEXT("RuntimeVideoRecorder DEMO"), false);
}

void URuntimeVideoRecorder::StopRecording_NativeAPI()
{
	IVideoRecordingSystem* VideoRecordingSubsystem = IPlatformFeaturesModule::Get().GetVideoRecordingSystem();
	VideoRecordingSubsystem->FinalizeRecording(true, INVTEXT("Recording"), INVTEXT("RuntimeVideoRecorder DEMO"), false);
}

void URuntimeVideoRecorder::MakeScreenshot(const FString& OutFilename, bool bShowUI)
{
	FScreenshotRequest::RequestScreenshot(OutFilename, bShowUI, false);
}

void URuntimeVideoRecorder::Initialize(FSubsystemCollectionBase& Collection)
{
	LogDemoDescription();
}

void URuntimeVideoRecorder::Deinitialize()
{
	LogDemoDescription();
}