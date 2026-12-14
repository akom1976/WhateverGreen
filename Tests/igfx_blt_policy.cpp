#include "../WhateverGreen/kern_igfx_blt_policy.hpp"

using BacklightPolicy::Result;
using BacklightPolicy::allowFallback;

struct Site {
	const char *name;
	bool checked;
};

// Two sites for CFL, three for KBL. Fail at each possible probe or write.
constexpr bool exercise(unsigned sites, unsigned failure, Result expected) {
	Site list[] {{"first", false}, {"second", false}, {"third", false}, {nullptr, false}};
	list[sites].name = nullptr;
	unsigned probes = 0, writes = 0;
	bool premature = false;
	auto probe = [&](Site &site) {
		site.checked = true;
		if (++probes == failure && expected != Result::WriteFailed)
			return expected;
		return Result::Ready;
	};
	auto write = [&](Site &site) {
		if (!site.checked || probes != sites)
			premature = true;
		++writes;
		return expected != Result::WriteFailed || writes != failure;
	};
	const auto result = BacklightPolicy::prepareAndApply(list, probe, write);
	if (result != expected || premature)
		return false;
	if (expected == Result::Ready)
		return probes == sites && writes == sites;
	if (expected == Result::WriteFailed)
		return probes == sites && writes == failure;
	return probes == failure && writes == 0;
}

constexpr bool checkSequences(unsigned sites) {
	for (unsigned i = 1; i <= sites; ++i)
		if (!exercise(sites, i, Result::ProbeFailed) ||
			!exercise(sites, i, Result::MissingSymbol) ||
			!exercise(sites, i, Result::WriteFailed))
			return false;
	return exercise(sites, 0, Result::Ready);
}
static_assert(checkSequences(2));
static_assert(checkSequences(3));
static_assert(allowFallback(true, 6, false, Result::ProbeFailed));
static_assert(allowFallback(true, 7, false, Result::ProbeFailed));
static_assert(!allowFallback(true, 5, false, Result::ProbeFailed));
static_assert(!allowFallback(false, 6, false, Result::ProbeFailed));
static_assert(!allowFallback(true, 6, true, Result::ProbeFailed));
static_assert(!allowFallback(true, 6, false, Result::MissingSymbol));
static_assert(!allowFallback(true, 6, false, Result::WriteFailed));
static_assert(!allowFallback(true, 6, false, Result::Ready));
