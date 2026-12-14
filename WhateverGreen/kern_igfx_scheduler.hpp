#pragma once

// A zero override means leave the key alone, including when it is absent.
// Never write zero to either driver property to request native behaviour.
namespace IntelScheduler {
	constexpr bool blockPreserve(bool keep, bool appleMode, bool kblOrCfl) {
		return keep && !appleMode && kblOrCfl;
	}

	struct Plan {
		unsigned scheduler;
		bool forceWake;

		constexpr bool changesDevelopment(bool wakeAvailable) const {
			return scheduler != 0 || (forceWake && wakeAvailable);
		}
	};

	// Keep WEG's existing GuC policy unless explicitly preserving the driver.
	// 4 = reference scheduler, 5 = host preemptive since Catalina,
	// 2 = disable firmware on older releases. Apple mode leaves the key alone.
	// See https://github.com/acidanthera/bugtracker/issues/748
	constexpr Plan select(bool tahoe, bool keepScheduler, bool nativeWake,
						  bool appleFirmware, bool genericFirmware, bool catalinaOrNewer, bool wakeEnabled) {
		const bool preserve = appleFirmware || (tahoe && keepScheduler);
		const unsigned scheduler = preserve ? 0U : genericFirmware ? 4U : catalinaOrNewer ? 5U : 2U;
		return {scheduler, wakeEnabled && !(tahoe && nativeWake)};
	}

	// Check shared dependencies again immediately before writing the dictionary.
	template <typename Set>
	constexpr bool stage(Plan plan, bool wakeAvailable, Set set) {
		if (plan.scheduler && !set("GraphicsSchedulerSelect", plan.scheduler))
			return false;
		if (plan.forceWake && wakeAvailable && !set("MultiForceWakeSelect", 1U))
			return false;
		return true;
	}
}
