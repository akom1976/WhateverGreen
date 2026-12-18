#pragma once

#ifdef DEBUG
#include <Headers/kern_api.hpp>
#include <IOKit/IORegistryEntry.h>

namespace TahoeDiag {
	inline bool enabled() {
		return getKernelVersion() == KernelVersion::Tahoe && checkKernelArgument("-wegdbg");
	}

	// Registry root is borrowed. Never retain a driver or connect to a display here.
	inline void publish(const char *key, const char *value) {
		if (!enabled())
			return;
		auto root = IORegistryEntry::getRegistryRoot();
		if (!root || !root->setProperty(key, value))
			DBGLOG("weg", "could not publish %s", key);
	}
}
#endif
