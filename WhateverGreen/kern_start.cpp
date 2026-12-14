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
#include "kern_boot_policy.hpp"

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
		const auto mode = lilu.getRunMode();
		const bool noRecovery = checkKernelArgument("-wegnorec");
		DBGLOG("weg", "Tahoe fork phase 13 boot mode=0x%x wegnorec=%d", mode, noRecovery);
		if (WegBootPolicy::skipInit(noRecovery, mode)) {
			SYSLOG("weg", "-wegnorec: installer or recovery detected, WhateverGreen stays inactive");
			return;
		}
		weg.init();
	}
};
