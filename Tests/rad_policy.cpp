#include "../WhateverGreen/kern_rad_policy.hpp"

// Check every combination of OS family, the three switches and -raddvi.
constexpr bool checkPolicy() {
	for (unsigned bits = 0; bits < 32; ++bits) {
		const bool tahoe = bits & 1, disable = bits & 2, minimal = bits & 4;
		const bool full = bits & 8, dvi = bits & 16;
		const auto mode = RadPolicy::select(tahoe, disable, minimal, full);
		const auto count = RadPolicy::parserCount(mode, dvi);
		if (disable) {
			if (count != 0 || mode != RadPolicy::Mode::Disabled)
				return false;
		} else {
			if (count < 2 || count > 4)
				return false;
			if (mode == RadPolicy::Mode::Disabled)
				return false;
			if (count != ((full || dvi || (!minimal && !tahoe)) ? 4U : 2U))
				return false;
		}
	}
	return true;
}
static_assert(checkPolicy(), "Unexpected AMDSupport parser routing");
