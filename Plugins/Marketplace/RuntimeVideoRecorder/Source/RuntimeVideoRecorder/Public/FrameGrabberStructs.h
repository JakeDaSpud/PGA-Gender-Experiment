// Copyright 2023-2025 Petr Leontev. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "SampleBuffer.h"
#include "RHI.h"

struct FCapturedVideoFrame
{
    // this is always BGRA!
    TArray<uint8> Data;
    FTimespan Timestamp;
    int32 Width;
    int32 Height;
    EPixelFormat PixelFormat;
};

struct FCapturedAudioFrame
{
    Audio::TSampleBuffer<float> Data;
    FTimespan Timestamp;
};