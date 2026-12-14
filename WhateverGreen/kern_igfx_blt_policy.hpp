#pragma once

namespace BacklightPolicy {
	enum class Result { Ready, MissingSymbol, ProbeFailed, WriteFailed };

	// Darwin 25.6 spans multiple Tahoe builds. A failed probe is also required.
	constexpr bool allowFallback(bool tahoe, int minor, bool started, Result result) {
		return tahoe && minor >= 6 && !started && result == Result::ProbeFailed;
	}

	// A later probe can fail even if the first one succeeds. No writes until
	// all the descriptors have passed. Never treat a write failure as a probe.
	template <typename Descriptor, typename Probe, typename Apply>
	constexpr Result prepareAndApply(Descriptor *first, Probe probe, Apply apply) {
		for (auto item = first; item->name; ++item) {
			auto result = probe(*item);
			if (result != Result::Ready)
				return result;
		}
		for (auto item = first; item->name; ++item)
			if (!apply(*item))
				return Result::WriteFailed;
		return Result::Ready;
	}
}
