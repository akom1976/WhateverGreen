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
