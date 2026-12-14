#pragma once

#include <Headers/kern_api.hpp>

namespace WegBootPolicy {
	constexpr bool skipInit(bool noRecovery, uint32_t mode) {
		return noRecovery && (mode & LiluAPI::RunningInstallerRecovery) != 0;
	}
}
