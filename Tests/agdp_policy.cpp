#include <initializer_list>
#include "../WhateverGreen/kern_agdp_policy.hpp"

using namespace AgdpPolicy;

static_assert(candidate(true, true, 6, true, 1));
static_assert(!candidate(false, true, 6, true, 1)); // explicit detect
static_assert(!candidate(true, false, 6, true, 1));
static_assert(!candidate(true, true, 5, true, 1));
static_assert(candidate(true, true, 7, true, 1));
static_assert(candidate(true, true, 12, true, 1));
static_assert(!candidate(true, false, 7, true, 1));
static_assert(!candidate(false, true, 7, true, 1));
static_assert(!candidate(true, true, 7, false, 1));
static_assert(!candidate(true, true, 7, true, 2));
static_assert(!candidate(true, true, 6, false, 1));
static_assert(!candidate(true, true, 6, true, 0));
static_assert(!candidate(true, true, 6, true, 2));

constexpr Profile tested {0x73FF, 0xC1, 0x1458, 0x2338, 0x8086, 0x3E98, 0x3E980003};
static_assert(useNative(tested));
static_assert(!useNative({}));

constexpr bool rejectsChange(unsigned Profile::*field) {
	auto p = tested;
	p.*field ^= 1;
	return !useNative(p);
}

static_assert(rejectsChange(&Profile::amdDevice));
static_assert(rejectsChange(&Profile::revision));
static_assert(rejectsChange(&Profile::subsystemVendor));
static_assert(rejectsChange(&Profile::subsystem));
static_assert(rejectsChange(&Profile::intelVendor));
static_assert(rejectsChange(&Profile::intelDevice));
static_assert(rejectsChange(&Profile::framebuffer));

constexpr bool trialBoard(unsigned vendor, unsigned device, bool expected) {
	auto p = tested;
	p.subsystemVendor = vendor;
	p.subsystem = device;
	if (useNative(p) || useNative(p, true) != expected)
		return false;
	for (auto field : {&Profile::amdDevice, &Profile::revision, &Profile::intelVendor,
			&Profile::intelDevice, &Profile::framebuffer}) {
		auto changed = p;
		changed.*field ^= 1;
		if (useNative(changed, true))
			return false;
	}
	return true;
}

static_assert(useNative(tested, true));
static_assert(trialBoard(0x1462, 0x5021, true));
static_assert(trialBoard(0x148C, 0x2412, true));
static_assert(trialBoard(0x1DA2, 0x448E, true));
static_assert(trialBoard(0x1462, 0x5022, false)); // MSI non-XT
static_assert(trialBoard(0x1849, 0x5218, false)); // ASRock non-XT
static_assert(trialBoard(0x1462, 0x2412, false)); // mixed pair
static_assert(trialBoard(0, 0, false));
static_assert(trialBoard(0xFFFF, 0xFFFF, false));
