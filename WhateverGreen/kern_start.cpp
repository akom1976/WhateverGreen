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

// Release candidate number, set once as TAHOE_RC in the Xcode project.
#ifndef TAHOE_RC
#define TAHOE_RC 0
#endif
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
		DBGLOG("weg", "Tahoe RC%d %sb%d boot mode=0x%x wegnorec=%d", TAHOE_RC, xStringify(MODULE_VERSION), TAHOE_RC, mode, noRecovery);
		if (WegBootPolicy::skipInit(noRecovery, mode)) {
			SYSLOG("weg", "-wegnorec: installer or recovery detected, WhateverGreen stays inactive");
			return;
		}
		weg.init();
	}
};
