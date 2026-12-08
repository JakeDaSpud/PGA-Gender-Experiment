// Copyright 2023-2025 Petr Leontev. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/ObjectMacros.h"

UENUM(BlueprintType)
enum class ERuntimeEncoderProfile : uint8
{
    Profile_Baseline = 0,
    Profile_Main = 1,
    Profile_High = 2,
};

UENUM(BlueprintType)
enum class ERuntimeEncoderRCMode : uint8
{
    RC_Bitrate = 0,
    RC_Quality = 1
};
