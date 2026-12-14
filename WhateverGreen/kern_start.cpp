//
//  kern_start.cpp
//  WhateverGreen
//
//  Copyright © 2017 vit9696. All rights reserved.
//

#include <Headers/plugin_start.hpp>
#include <Headers/kern_api.hpp>
#include <Headers/kern_util.hpp>

#include "kern_weg.hpp"

static WEG weg;

static const char *bootargOff[] {
	"-wegoff"
};

static const char *bootargDebug[] {
	"-wegdbg"
};

static const char *bootargBeta[] {
	"-wegbeta"
};

PluginConfiguration ADDPR(config) {
	xStringify(PRODUCT_NAME),
	parseModuleVersion(xStringify(MODULE_VERSION)),
	LiluAPI::AllowNormal | LiluAPI::AllowInstallerRecovery | LiluAPI::AllowSafeMode,
	bootargOff,
	arrsize(bootargOff),
	bootargDebug,
	arrsize(bootargDebug),
	bootargBeta,
	arrsize(bootargBeta),
	KernelVersion::SnowLeopard,
	KernelVersion::Tahoe,
	[]() {
		// Stay inactive in the installer and recovery on request: several macOS 26 setups
		// only get through installation with WhateverGreen disabled.
		if (checkKernelArgument("-wegnorec") && (lilu.getRunMode() & LiluAPI::RunningInstallerRecovery)) {
			SYSLOG("weg", "-wegnorec: installer or recovery detected, WhateverGreen stays inactive");
			return;
		}
		weg.init();
	}
};
