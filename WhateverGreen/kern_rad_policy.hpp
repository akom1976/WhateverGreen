#pragma once

// Modern AMDSupport only. Both getConnectorInfo variants are required for
// priority-only configurations and the automatic framebuffer limit.
namespace RadPolicy {
	enum class Mode { Disabled, Minimal, Full };

	constexpr Mode select(bool disable, bool minimal, bool full) {
		if (disable)
			return Mode::Disabled;
		return minimal && !full ? Mode::Minimal : Mode::Full;
	}

	constexpr unsigned parserCount(Mode mode, bool dvi) {
		if (mode == Mode::Disabled)
			return 0;
		return mode == Mode::Minimal && !dvi ? 2 : 4;
	}

	// A count mismatch permits scalar property updates only.
	constexpr bool tableAccessible(unsigned input, unsigned detected) {
		return !input || detected <= input;
	}

	// An unknown input limit must not authorise expansion.
	constexpr bool acceptsCount(unsigned requested, unsigned input, unsigned detected) {
		return requested && requested <= 255 && requested <= (input ? input : detected);
	}

	constexpr unsigned priorityPasses(unsigned senses, unsigned types) {
		return senses + types + 1;
	}

	// Full brightness requires bit 16 in addition to the 8-bit PWM field.
	constexpr unsigned naviPwm(unsigned long long level, unsigned maximum) {
		if (!maximum)
			return 0;
		if (level >= maximum)
			return 0x1FF00;
		return static_cast<unsigned>(level * 255 / maximum) << 8;
	}

	constexpr bool needsTimingFallback(bool accepted, unsigned status) {
		return !accepted || status < 1 || status > 3;
	}
}
