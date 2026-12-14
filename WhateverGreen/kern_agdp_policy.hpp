#pragma once

namespace AgdpPolicy {
	// Test D on Darwin 25.6. Match reported PCI properties, including the
	// board partner: 0x73FF alone is shared by multiple Navi 23 cards.
	struct Profile {
		unsigned amdDevice, revision, subsystemVendor, subsystem;
		unsigned intelVendor, intelDevice, framebuffer;
	};

	constexpr bool candidate(bool implicit, bool tahoe, unsigned minor, bool boardMatches,
							 unsigned long externalCount) {
		return implicit && tahoe && minor >= 6 && boardMatches && externalCount == 1;
	}

	constexpr bool useNative(Profile p, bool trial = false) {
		if (p.amdDevice != 0x73FF || p.revision != 0xC1 || p.intelVendor != 0x8086 ||
			p.intelDevice != 0x3E98 || p.framebuffer != 0x3E980003)
			return false;
		if (p.subsystemVendor == 0x1458 && p.subsystem == 0x2338)
			return true;

		// PCI IDs identify candidates only. Require opt-in until hardware validation.
		return trial && ((p.subsystemVendor == 0x1462 && p.subsystem == 0x5021) || // MSI MECH 2X
			(p.subsystemVendor == 0x148C && p.subsystem == 0x2412) || // PowerColor Red Devil
			(p.subsystemVendor == 0x1DA2 && p.subsystem == 0x448E));  // Sapphire Pulse
	}
}
