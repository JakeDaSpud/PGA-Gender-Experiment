// Copyright 2023-2025 Petr Leontev. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

#include "FrameGrabberStructs.h"

enum class ERuntimeEncoderProfile : uint8;
enum class ERuntimeEncoderRCMode : uint8;

class IRuntimeEncoder
{
public:
    virtual ~IRuntimeEncoder() = default;

    virtual bool InitializeEnc(
        int32 InWidth, int32 InHeight,
        int32 InFPS,
        int32 InVideoBitrate,
        ERuntimeEncoderProfile InVideoProfile,
        ERuntimeEncoderRCMode InRCMode,
        bool bInFrameRateIndependent,
        bool bInEnableAudioRecording,
        float InLastSecondsToRecord,
        const FString& InFilename
    ) = 0;
    virtual bool StartEncoding() = 0;
    virtual bool StopEncoding() = 0;
    virtual bool IsEncoding() const = 0;
    virtual bool IsEncodingError() const = 0;

    virtual void PushVideoFrame(FCapturedVideoFrame&& Frame) = 0;
    virtual void PushAudioFrame(FCapturedAudioFrame&& Frame) = 0;
};