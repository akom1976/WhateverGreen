#pragma once

namespace AgdpPolicy {
	// Tests N1, N1 bis and N2 on Darwin 25.6. Match reported PCI properties, including the
	// board partner: 0x73FF alone is shared by multiple Navi 23 cards.
	struct Profile {
		unsigned amdDevice, revision, subsystemVendor, subsystem;
		unsigned intelVendor, intelDevice, framebuffer;
	};

	constexpr bool candidate(bool implicit, bool tahoe, unsigned minor, bool boardMatches,
							 unsigned long externalCount) {
		return implicit && tahoe && minor >= 6 && boardMatches && externalCount == 1;
	}

	// Only the hardware-tested Gigabyte card. Other boards keep upstream detection.
	constexpr bool usePikeraOnly(Profile p) {
		return p.amdDevice == 0x73FF && p.revision == 0xC1 && p.intelVendor == 0x8086 &&
			p.intelDevice == 0x3E98 && p.framebuffer == 0x3E980003 &&
			p.subsystemVendor == 0x1458 && p.subsystem == 0x2338;
	}
}
