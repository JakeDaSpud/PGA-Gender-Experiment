// Copyright 2023-2025 Petr Leontev. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "PixelFormat.h"
#include "Templates/RefCounting.h"
#include "Runtime/Launch/Resources/Version.h"


#if ENGINE_MAJOR_VERSION > 4
#if ENGINE_MINOR_VERSION > 0
typedef TRefCountPtr<class FRHITexture> FTextureTypeRef;
#else
typedef FTexture2DRHIRef FTextureTypeRef;
#endif
#else
typedef FTexture2DRHIRef FTextureTypeRef;
#endif


class FFrameProvider
{
public:
    virtual ~FFrameProvider() = default;

    virtual FTextureTypeRef GetRenderResource() const = 0;

    virtual FIntPoint GetFrameSize() const = 0;

    /** Get the rectangle within which to read pixels */
    virtual FIntRect GetCaptureRect() const = 0;

    /** If applicable, get the window size that we expect from the BackBuffer (if applicable). WindowSize == CaptureSize For RT */
    virtual FIntPoint GetWindowSize() const = 0;

    virtual EPixelFormat GetPixelFormat() const = 0;

    virtual bool IsLinearColorSpace() const = 0;
};
