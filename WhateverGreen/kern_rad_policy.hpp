#pragma once

// Modern AMDSupport only. Both getConnectorInfo variants are required for
// priority-only configurations and the automatic framebuffer limit.
namespace RadPolicy {
	enum class Mode { Disabled, Minimal, Full };

	constexpr Mode select(bool tahoe, bool disable, bool minimal, bool full) {
		if (disable)
			return Mode::Disabled;
		return full || !(tahoe || minimal) ? Mode::Full : Mode::Minimal;
	}

	constexpr unsigned parserCount(Mode mode, bool dvi) {
		if (mode == Mode::Disabled)
			return 0;
		return mode == Mode::Minimal && !dvi ? 2 : 4;
	}

	// An unknown input limit must not authorise expansion.
	constexpr bool acceptsCount(unsigned requested, unsigned input, unsigned detected) {
		return requested && requested <= 255 && requested <= (input ? input : detected);
	}

	constexpr unsigned priorityPasses(unsigned senses, unsigned types) {
		return senses + types + 1;
	}
}
