// Copyright 2023-2025 Petr Leontev. All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"

class FRuntimeVideoRecorderModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
