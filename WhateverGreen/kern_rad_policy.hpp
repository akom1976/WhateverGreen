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
}
