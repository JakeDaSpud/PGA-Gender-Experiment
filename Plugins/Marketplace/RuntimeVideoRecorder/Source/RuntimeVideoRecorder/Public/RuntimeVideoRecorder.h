// Copyright 2023-2025 Petr Leontev. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/EngineSubsystem.h"
#include "HAL/ThreadSafeBool.h"
#include "HAL/ThreadSafeCounter.h"
#include "Async/Future.h"
#include "UObject/ObjectMacros.h"
#include "Engine/LatentActionManager.h"
#include "Delegates/IDelegateInstance.h"
#include "Camera/CameraComponent.h"
#include "CineCameraComponent.h"

#include "RuntimeEncoderSettings.h"
#include "RuntimeVideoRecorder.generated.h"

class UTextureRenderTarget2D;
class FFrameProvider;

struct FRuntimeRecordingConfig
{
    FString OutFilename;
    int32 TargetFPS;
    int32 Width;
    int32 Height;
    int32 VideoBitrate;
    ERuntimeEncoderProfile VideoProfile;
    ERuntimeEncoderRCMode RCMode;
    bool bFrameRateIndependent;
    bool bAllowManualCaptureOnly;
    bool bEnableAudioRecording;
    float LastSecondsToRecord;
};

UCLASS()
class RUNTIMEVIDEORECORDER_API URuntimeVideoRecorder : public UEngineSubsystem
{
    GENERATED_BODY()
    
public:
    /**
     * Starts recording video from a game/editor viewport.
     *
     * @param OutFilename - The filename of the output video file.
     * @param TargetFPS - The desired FPS (frames per second) for Video Encoder! TargetFPS can match the result one when your game/app runs at least at specified FPS value.
       TargetFPS is explicitly applied to the result video when frame rate independent encoding is enabled! Use -1 for default FPS (30).
     * @param Width - The desired width of the recorded video. Use -1 for default width. Default is viewport width.
     * @param Height - The desired height of the recorded video. Use -1 for default height. Default is viewport width.
     * @param VideoBitrate - The target bitrate of the recorded video. Use -1 for default bitrate (20000000)
     * @param bFrameRateIndependent - Whether the timestamps for video samples depend on the application frame rate (audio recording will be disabled!).
     * @param bAllowManualCaptureOnly - Whether to allow only video a manual frame capture of video frames. Default is false.
     * @param VideoProfile - H264 profile. Default is Main. Only supported on Windows.
     * @param RCMode - Rate Control mode. Default is Quality. Only supported on Windows.
     * @param bEnableAudioRecording - Whether to record in-game audio.
     * @param LastSecondsToRecord - If greater than 0, only records the last X seconds of footage. Max duration is 10 mins.
     *
     * @return True if the recording started successfully, false if there is an active recording already
     *         or if there was an initialization failure.
     */
    UFUNCTION(BlueprintCallable, Category = "RuntimeVideoRecorder | Video")
    bool StartRecording(
        const FString& OutFilename,
        int32 TargetFPS = -1, int32 Width = -1, int32 Height = -1,
        int32 VideoBitrate = -1,
        ERuntimeEncoderProfile VideoProfile = ERuntimeEncoderProfile::Profile_Main,
        ERuntimeEncoderRCMode RCMode = ERuntimeEncoderRCMode::RC_Quality,
        bool bFrameRateIndependent = false,
        bool bAllowManualCaptureOnly = false,
        bool bEnableAudioRecording = false,
        float LastSecondsToRecord = -1.0
    );

    /**
     * Starts recording video from a render target.
     *
     * @param OutFilename - The filename of the output video file.
     * @param RenderTarget - Render target to use for recording a video. User must update Render Target at FPS they like.
     * @param TargetFPS - The desired FPS (frames per second) for Video Encoder! TargetFPS can match the result one when your game/app runs at least at specified FPS value.
       TargetFPS is explicitly applied to the result video when frame rate independent encoding is enabled! Use -1 for default FPS (30).
     * @param Width - The desired width of the recorded video. Use -1 for default width. Default is viewport width.
     * @param Height - The desired height of the recorded video. Use -1 for default height. Default is viewport width.
     * @param VideoBitrate - The target bitrate of the recorded video. Use -1 for default bitrate (20000000)
     * @param bFrameRateIndependent - Whether the timestamps for video samples depend on the application frame rate (audio recording will be disabled!)
     * @param bAllowManualCaptureOnly - Whether to allow only video a manual frame capture of video frames. Default is false.
     * @param VideoProfile - H264 profile. Default is Main. Only supported on Windows.
     * @param RCMode - Rate Control mode. Default is Quality. Only supported on Windows.
     * @param bEnableAudioRecording - Whether to record in-game audio.
     * @param LastSecondsToRecord - If greater than 0, only records the last X seconds of footage. Max duration is 10 mins.
     *
     * @return True if the recording started successfully, false if there is an active recording already
     *         or if there was an initialization failure.
     */
    UFUNCTION(BlueprintCallable, Category = "RuntimeVideoRecorder | Video")
    bool StartRecordingRenderTarget(
        UTextureRenderTarget2D* RenderTarget,
        const FString& OutFilename,
        int32 TargetFPS = -1, int32 Width = -1, int32 Height = -1,
        int32 VideoBitrate = -1,
        ERuntimeEncoderProfile VideoProfile = ERuntimeEncoderProfile::Profile_Main,
        ERuntimeEncoderRCMode RCMode = ERuntimeEncoderRCMode::RC_Quality,
        bool bFrameRateIndependent = false,
        bool bAllowManualCaptureOnly = false,
        bool bEnableAudioRecording = false,
        float LastSecondsToRecord = -1.0
    );

    /**
     * Starts recording video using a camera view.
     *
     * @param OutFilename - The filename of the output video file.
     * @param Camera - Camera component to use for recording a video. User has to ensure Camera is set up properly (i.e. view position and rotation are valid).
     * @param TargetFPS - The desired FPS (frames per second) for Video Encoder! TargetFPS can match the result one when your game/app runs at least at specified FPS value.
       TargetFPS is explicitly applied to the result video when frame rate independent encoding is enabled! Use -1 for default FPS (30).
     * @param Width - The desired width of the recorded video. Use -1 for default width. Default is viewport width.
     * @param Height - The desired height of the recorded video. Use -1 for default height. Default is viewport width.
     * @param VideoBitrate - The target bitrate of the recorded video. Use -1 for default bitrate (20000000)
     * @param bFrameRateIndependent - Whether the timestamps for video samples depend on the application frame rate (audio recording will be disabled!)
     * @param bAllowManualCaptureOnly - Whether to allow only video a manual frame capture of video frames. Default is false.
     * @param VideoProfile - H264 profile. Default is Main. Only supported on Windows.
     * @param RCMode - Rate Control mode. Default is Quality. Only supported on Windows.
     * @param bEnableAudioRecording - Whether to record in-game audio.
     * @param LastSecondsToRecord - If greater than 0, only records the last X seconds of footage. Max duration is 10 mins.
     *
     * @return True if the recording started successfully, false if there is an active recording already
     *         or if there was an initialization failure.
     */
    UFUNCTION(BlueprintCallable, Category = "RuntimeVideoRecorder | Video")
    bool StartRecordingCamera(
        UCameraComponent* Camera,
        const FString& OutFilename,
        int32 TargetFPS = -1, int32 Width = -1, int32 Height = -1,
        int32 VideoBitrate = -1,
        ERuntimeEncoderProfile VideoProfile = ERuntimeEncoderProfile::Profile_Main,
        ERuntimeEncoderRCMode RCMode = ERuntimeEncoderRCMode::RC_Quality,
        bool bFrameRateIndependent = false,
        bool bAllowManualCaptureOnly = false,
        bool bEnableAudioRecording = false,
        float LastSecondsToRecord = -1.0
    );

    /**
     * Starts recording video using a cine camera view.
     *
     * @param OutFilename - The filename of the output video file.
     * @param Camera - Camera component to use for recording a video. User has to ensure Camera is set up properly (i.e. view position and rotation are valid).
     * @param TargetFPS - The desired FPS (frames per second) for Video Encoder! TargetFPS can match the result one when your game/app runs at least at specified FPS value.
       TargetFPS is explicitly applied to the result video when frame rate independent encoding is enabled! Use -1 for default FPS (30).
     * @param Width - The desired width of the recorded video. Use -1 for default width. Default is viewport width.
     * @param Height - The desired height of the recorded video. Use -1 for default height. Default is viewport width.
     * @param VideoBitrate - The target bitrate of the recorded video. Use -1 for default bitrate (20000000)
     * @param bFrameRateIndependent - Whether the timestamps for video samples depend on the application frame rate (audio recording will be disabled!)
     * @param bAllowManualCaptureOnly - Whether to allow only video a manual frame capture of video frames. Default is false.
     * @param VideoProfile - H264 profile. Default is Main. Only supported on Windows.
     * @param RCMode - Rate Control mode. Default is Quality. Only supported on Windows.
     * @param bEnableAudioRecording - Whether to record in-game audio.
     * @param LastSecondsToRecord - If greater than 0, only records the last X seconds of footage. Max duration is 10 mins.
     *
     * @return True if the recording started successfully, false if there is an active recording already
     *         or if there was an initialization failure.
     */
    UFUNCTION(BlueprintCallable, Category = "RuntimeVideoRecorder | Video")
    bool StartRecordingCineCamera(
        UCineCameraComponent* Camera,
        const FString& OutFilename,
        int32 TargetFPS = -1, int32 Width = -1, int32 Height = -1,
        int32 VideoBitrate = -1,
        ERuntimeEncoderProfile VideoProfile = ERuntimeEncoderProfile::Profile_Main,
        ERuntimeEncoderRCMode RCMode = ERuntimeEncoderRCMode::RC_Quality,
        bool bFrameRateIndependent = false,
        bool bAllowManualCaptureOnly = false,
        bool bEnableAudioRecording = false,
        float LastSecondsToRecord = -1.0
    );

    /**
     * Perform a request to capture a single frame.
     *
     * This method allows the user to manually capture a single frame when recording is started
     * with the option bAllowManualCaptureOnly set to true. It is used to capture frames individually
     * rather than automatically at a specific interval. This function can be called to capture
     * a frame at the desired moment during the recording process.
     *
     * @return True if the frame capture request was successful, false otherwise.
     */
    UFUNCTION(BlueprintCallable, Category = "RuntimeVideoRecorder | Video")
    bool CaptureSingleFrame();

    /**
     * Get the current recording status.
     *
     * This method retrieves the current status of the recording, indicating whether
     * recording is in progress or not.
     *
     * @return True if recording is in progress, false otherwise.
     */
    UFUNCTION(BlueprintCallable, Category = "RuntimeVideoRecorder | Video")
    bool IsRecordingInProgress() const;

    /**
     * Stop the video recording.
     *
     * This method allows the user to stop an ongoing video recording. It does nothing if
     * there is no active recording going on.
     */
    UFUNCTION(BlueprintCallable, Category = "RuntimeVideoRecorder | Video", meta = (Latent, LatentInfo = "LatentInfo", HidePin = "WorldContextObject", DefaultToSelf = "WorldContextObject"))
    void StopRecording(FLatentActionInfo LatentInfo, UObject* WorldContextObject = nullptr);

    /**
     * Request to stop the video recording. Might be handy for C++ users
     * This API is synchronous. Also useful for UE4 users as StopRecording causes infinite recursion in UE4
     *
     * Use IsRecordingInProgress() to check status of the recording progress!
     */
    UFUNCTION(BlueprintCallable, Category = "RuntimeVideoRecorder | Video")
    void StopRecording_NativeAPI();


    /**
     * Makes a screenshot
     *
     * This method allows the user to make a screenshot of current viewport
     *
     * @param OutFilename - The filename of the screenshot image
     * @param bShowUI - Show viewport UI?
     */

    UFUNCTION(BlueprintCallable, Category = "RuntimeVideoRecorder | Screenshot")
    void MakeScreenshot(const FString& OutFilename, bool bShowUI);

protected:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

private:
};