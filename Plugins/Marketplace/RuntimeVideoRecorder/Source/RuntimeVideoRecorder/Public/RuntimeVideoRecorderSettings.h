// Copyright 2023-2025 Petr Leontev. All Rights Reserved.

#pragma once
#include "CoreMinimal.h"
#include "RuntimeVideoRecorderSettings.generated.h"


UCLASS(config=Engine, defaultconfig, meta=(DisplayName="RuntimeVideoRecorder"))
class RUNTIMEVIDEORECORDER_API URuntimeVideoRecorderSettings : public UObject
{
    GENERATED_BODY()
    
public:
    /* This flag enables hardware acceleration (HA) on Windows, Oculus and Android */
    UPROPERTY(config, EditAnywhere, Category = RuntimeVideoRecorder)
    bool bUseHardwareAcceleration = true;

    /* This flag enables hardware acceleration (HA) on Windows for all vendors (AMD, Intel, NVIDIA) */
    UPROPERTY(config, EditAnywhere, Category = RuntimeVideoRecorder)
    bool bForceHardwareAccelerationForAllVendors = false;

    /* This flag allows to dump each captured frame on disk to investigate encoding issues */
    UPROPERTY(config, EditAnywhere, Category = RuntimeVideoRecorder)
    bool bDebugDumpEachFrame = false;

    /* This flag sets maximum value for N for this feature: "Record last N seconds of footage". Default value is 10 mins */
    UPROPERTY(config, EditAnywhere, Category = RuntimeVideoRecorder)
    float MaxLastSecondsToRecord = 600;
};
