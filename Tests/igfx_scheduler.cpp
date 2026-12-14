#include "../WhateverGreen/kern_igfx_scheduler.hpp"

constexpr bool equalKey(const char *a, const char *b) {
	while (*a && *a == *b) {
		++a;
		++b;
	}
	return *a == *b;
}

// Three OS groups, three resolved firmware modes, two flags, platform
// ForceWake support and dependency availability: 144 combinations.
constexpr bool checkPlans() {
	for (unsigned os = 0; os < 3; ++os) {
		for (unsigned fw = 0; fw < 3; ++fw) {
			for (unsigned flags = 0; flags < 16; ++flags) {
				const bool keep = flags & 1, native = flags & 2;
				const bool supported = flags & 4, available = flags & 8;
				auto plan = IntelScheduler::select(os == 2, keep, native, fw == 2, fw == 1, os != 0, supported);
				unsigned expected = fw == 2 ? 0 : fw == 1 ? 4 : os == 0 ? 2 : 5;
				if (os == 2 && keep)
					expected = 0;
				const bool hook = supported && (os != 2 || !native);
				if (plan.forceWake != hook || plan.scheduler != expected)
					return false;
				const bool writeWake = hook && available;
				if (plan.changesDevelopment(available) != (expected != 0 || writeWake))
					return false;

				// Sentinels stand for any existing value, including absent keys.
				unsigned scheduler = 77, wake = 88, writes = 0;
				bool ok = IntelScheduler::stage(plan, available, [&](const char *name, unsigned value) {
					++writes;
					if (equalKey(name, "GraphicsSchedulerSelect"))
						scheduler = value;
					else if (equalKey(name, "MultiForceWakeSelect"))
						wake = value;
					else
						return false;
					return value != 0;
				});
				if (!ok || scheduler != (expected ? expected : 77) || wake != (writeWake ? 1U : 88U))
					return false;
				if (writes != static_cast<unsigned>(expected != 0) + static_cast<unsigned>(writeWake))
					return false;
			}
		}
	}
	return true;
}

constexpr bool rejectsFailedWrite(unsigned failAt) {
	unsigned calls = 0;
	bool staged = IntelScheduler::stage({5, true}, true, [&](const char *, unsigned) {
		return ++calls != failAt;
	});
	return !staged && calls == failAt;
}
static_assert(checkPlans());
static_assert(rejectsFailedWrite(1));
static_assert(rejectsFailedWrite(2));

static_assert(IntelScheduler::blockPreserve(true, false, true));
static_assert(!IntelScheduler::blockPreserve(false, false, true));
static_assert(!IntelScheduler::blockPreserve(true, true, true));
static_assert(!IntelScheduler::blockPreserve(true, false, false));

constexpr bool protectedPlans() {
	for (unsigned fw = 0; fw < 3; ++fw) {
		for (unsigned flags = 0; flags < 8; ++flags) {
			const bool requested = flags & 1, guarded = flags & 2, native = flags & 4;
			const bool blocked = IntelScheduler::blockPreserve(requested, fw == 2, guarded);
			const auto plan = IntelScheduler::select(true, requested && !blocked, native, fw == 2, fw == 1, true, true);
			const unsigned expected = fw == 2 || (requested && !guarded) ? 0 : fw == 1 ? 4 : 5;
			if (plan.scheduler != expected || plan.forceWake == native)
				return false;
		}
	}
	return true;
}
static_assert(protectedPlans());
