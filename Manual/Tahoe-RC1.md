# WhateverGreen 1.7.2-Tahoe-RC1

Experimental pre-release from the akom1976 fork. Requires Lilu 1.7.2
or newer. The archive contains the unchanged RELEASE kext from
[revision b4d9b0a](https://github.com/akom1976/WhateverGreen/commit/b4d9b0ab4023c00b7d57e9589596f65f59c39b80),
its license and these notes. The kext is unsigned. Bundle version 1.7.2 and identifier
`as.vit9696.WhateverGreen` are unchanged. Expected x86_64 UUID
`E66871E8-0654-3023-B040-851B5E368396`.

## Changes and scope

- Leave AppleGraphicsDevicePolicy unpatched by default on Darwin 25.6,
  board Mac-AF89B6D9451A490B, with exactly one external AMD 1002:73FF
  revision C1, subsystem 1458:2338, and built-in Intel 8086:3E98
  reporting framebuffer 0x3E980003. Explicit settings still win.
- Check Radeon connector counts and ATOM records. Preserve the automatic
  framebuffer limit when the detected count exceeds a nonzero input.
- Check Intel backlight probes before writing. Intel scheduler and
  ForceWake experiments remain opt-in. Avoid them during initial testing.

## Installation and rollback

1. Keep a working bootable EFI and use a separate test copy. Verify the
   downloaded ZIP against SHA256SUMS.txt before extracting.
2. Place the single WhateverGreen.kext bundle in EFI/OC/Kexts. Replace any
   previous copy as a whole. Enable it once in Kernel/Add after Lilu.
3. For the tested profile, start without WEG arguments or an agdpmod
   device property. Preserve unrelated settings. Verify the loaded UUID
   with `kmutil showloaded | grep WhateverGreen` and check display output.
4. If video fails after unlock, boot the known-good EFI and restore both
   the original config and kext. On this profile the previous build also
   reached the desktop with agdpmod=ignore.

## Evidence and limits

On Tahoe 26.7.3 (25G342), iMac20,2, RX 6600 XT and headless UHD 630,
RELEASE reached the desktop without WEG arguments. Metal compute, hardware
H.264 and HEVC at 720p, and three power-button wakes passed. The early
AGDP-selection log was unavailable. The observed result is consistent with
the intended policy. Automatic video selection did not identify a GPU.

A Radeon KIQ timeout appeared on sleep entry in 3/3 cycles with WEG and
2/2 without. No corresponding GPU restart was observed. No KIQ fix is
claimed. Multi-display, laptop backlights, other cards and long-term
stability remain unverified. These results cover one host.

[Detailed test matrix](https://github.com/akom1976/WhateverGreen/blob/tahoe-dev/Manual/Tahoe-Radeon.md#hardware-results-on-25g342)
