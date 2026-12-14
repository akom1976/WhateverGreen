#include "../WhateverGreen/kern_atom.hpp"
#include "../WhateverGreen/kern_con.hpp"

constexpr uint8_t endRecord[] {0xFF};
constexpr uint8_t zeroLength[] {2, 0};
constexpr uint8_t shortHeader[] {2, 1};
constexpr uint8_t shortI2C[] {1, 2};
constexpr uint8_t emptySense[] {1, 3, 0};
constexpr uint8_t validSense[] {2, 2, 1, 3, 0x93};
static_assert(getSenseID(nullptr) == 0);
static_assert(getSenseID(endRecord) == 0);
static_assert(getSenseID(zeroLength) == 0);
static_assert(getSenseID(shortHeader) == 0);
static_assert(getSenseID(shortI2C) == 0);
static_assert(getSenseID(emptySense) == 0);
static_assert(getSenseID(validSense) == 4);

static_assert(RADConnectors::valid(32, 2));
static_assert(RADConnectors::valid(48, 2));
static_assert(!RADConnectors::valid(0, 0));
static_assert(!RADConnectors::valid(31, 2));
static_assert(!RADConnectors::valid(49, 2));
static_assert(!RADConnectors::valid(48, 4));
