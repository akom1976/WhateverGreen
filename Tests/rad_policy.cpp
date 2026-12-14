#include "../WhateverGreen/kern_rad_policy.hpp"

// Check every combination of the three switches and -raddvi.
constexpr bool checkPolicy() {
	for (unsigned bits = 0; bits < 16; ++bits) {
		const bool disable = bits & 1, minimal = bits & 2;
		const bool full = bits & 4, dvi = bits & 8;
		const auto mode = RadPolicy::select(disable, minimal, full);
		const auto count = RadPolicy::parserCount(mode, dvi);
		if (disable) {
			if (count != 0 || mode != RadPolicy::Mode::Disabled)
				return false;
		} else {
			if (count < 2 || count > 4)
				return false;
			if (mode == RadPolicy::Mode::Disabled)
				return false;
			if (count != ((full || dvi || !minimal) ? 4U : 2U))
				return false;
		}
	}
	return true;
}
static_assert(checkPolicy(), "Unexpected AMDSupport parser routing");

static_assert(!RadPolicy::acceptsCount(0, 4, 2));
static_assert(RadPolicy::acceptsCount(1, 4, 2));
static_assert(RadPolicy::acceptsCount(4, 4, 2));
static_assert(!RadPolicy::acceptsCount(5, 4, 2));
static_assert(RadPolicy::acceptsCount(2, 0, 2));
static_assert(!RadPolicy::acceptsCount(3, 0, 2));
static_assert(!RadPolicy::acceptsCount(1, 0, 0));
static_assert(RadPolicy::acceptsCount(255, 255, 1));
static_assert(!RadPolicy::acceptsCount(256, 255, 1));
static_assert(!RadPolicy::acceptsCount(0xFFFFFFFFU, 255, 1));
static_assert(RadPolicy::priorityPasses(0, 5) == 6);
static_assert(RadPolicy::priorityPasses(249, 5) == 255);
static_assert(RadPolicy::priorityPasses(250, 5) == 256);
static_assert(RadPolicy::priorityPasses(255, 5) == 261);

// Full scale uses bit 16. Test the transition separately from the 8-bit ramp.
static_assert(RadPolicy::naviPwm(1, 0) == 0);
static_assert(RadPolicy::naviPwm(0, 1000) == 0);
static_assert(RadPolicy::naviPwm(5, 1000) == 0x100);
static_assert(RadPolicy::naviPwm(500, 1000) == 0x7F00);
static_assert(RadPolicy::naviPwm(999, 1000) == 0xFE00);
static_assert(RadPolicy::naviPwm(1000, 1000) == 0x1FF00);
static_assert(RadPolicy::naviPwm(0x80000000U, 0xFFFFFFFFU) == 0x7F00);
static_assert(RadPolicy::naviPwm(0x100000000ULL, 0xFFFFFFFFU) == 0x1FF00);

constexpr bool checkRamp() {
	unsigned previous = 0;
	for (unsigned level = 0; level <= 4096; ++level) {
		const auto pwm = RadPolicy::naviPwm(level, 4096);
		if (pwm < previous || (pwm & 255) || (level < 4096 && pwm >= 0x10000))
			return false;
		previous = pwm;
	}
	return previous == 0x1FF00;
}
static_assert(checkRamp());
static_assert(RadPolicy::needsTimingFallback(false, 2));
static_assert(RadPolicy::needsTimingFallback(true, 0));
static_assert(!RadPolicy::needsTimingFallback(true, 1));
static_assert(!RadPolicy::needsTimingFallback(true, 2));
static_assert(!RadPolicy::needsTimingFallback(true, 3));
static_assert(RadPolicy::needsTimingFallback(true, 4));

static_assert(RadPolicy::tableAccessible(0, 4));
static_assert(RadPolicy::tableAccessible(4, 4));
static_assert(RadPolicy::tableAccessible(4, 2));
static_assert(!RadPolicy::tableAccessible(2, 4));
static_assert(!RadPolicy::tableAccessible(254, 255));
