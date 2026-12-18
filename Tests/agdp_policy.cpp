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
static_assert(usePikeraOnly(tested));
static_assert(!usePikeraOnly({}));

constexpr bool rejectsChange(unsigned Profile::*field) {
	auto p = tested;
	p.*field ^= 1;
	return !usePikeraOnly(p);
}

static_assert(rejectsChange(&Profile::amdDevice));
static_assert(rejectsChange(&Profile::revision));
static_assert(rejectsChange(&Profile::subsystemVendor));
static_assert(rejectsChange(&Profile::subsystem));
static_assert(rejectsChange(&Profile::intelVendor));
static_assert(rejectsChange(&Profile::intelDevice));
static_assert(rejectsChange(&Profile::framebuffer));

// Untested boards, including the former -wegagdpxt candidates, keep upstream detection.
constexpr bool otherBoard(unsigned vendor, unsigned device) {
	auto p = tested;
	p.subsystemVendor = vendor;
	p.subsystem = device;
	return !usePikeraOnly(p);
}

static_assert(otherBoard(0x1462, 0x5021)); // MSI MECH 2X XT
static_assert(otherBoard(0x148C, 0x2412)); // PowerColor Red Devil XT
static_assert(otherBoard(0x1DA2, 0x448E)); // Sapphire Pulse XT
static_assert(otherBoard(0, 0));
static_assert(otherBoard(0xFFFF, 0xFFFF));
