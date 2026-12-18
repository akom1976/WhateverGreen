# Radeon diagnostics on macOS Tahoe

Use a separate test EFI and keep a working boot option. Record the OS build,
GPU PCI ID, display ports, boot phase, WEG commit and loaded Lilu version.
Start with Lilu 1.7.2 and a DEBUG build of WhateverGreen with `-wegdbg`.
Keep the GPU properties and other plugins unchanged between comparisons.
This branch requires Lilu 1.7.2 or newer for all GPUs. Commit c9c76a1 is the logging-only baseline.

For a completed boot, inspect the kernel log on the test machine.

```sh
kmutil showloaded | grep -Ei 'Lilu|WhateverGreen'
log show --last boot --style compact --predicate 'process == "kernel" AND (eventMessage CONTAINS "AMDSupport" OR eventMessage CONTAINS "getConnectorsInfo")'
```

Early messages may be missing. A log from a later boot cannot establish
what happened in the installer. Remove identifying information before sharing.

| Marker | Interpretation |
| --- | --- |
| begin | Darwin version and Lilu mode bits (1 normal, 2 installer/recovery, 4 safe). Record the real boot phase separately, especially during OTA. AGDP, VESA and DVI indicate requested options. |
| originals | Nonzero saved original addresses after the connector routing batch. These flags do not prove a wrapper ran. No addresses are printed. |
| routed | Boolean result of the individual notifyLinkChange or TestVRAM routing request. |
| input / detected | Count before and after the original call. Logged before the table guard. |
| property / atom | presence of the connectors property and presence of an ATOM context. The shared helper can also run on legacy drivers. |
| requested / original | Raw connector-count before conversion to the driver's byte-sized count. A request is not proof of a successful copy. Check the existing installed or invalid-size message. |
| priority entries / output | Priority list length used by the driver path and final count. Neither measures active displays. |

## Comparison plan

Compare the upstream baseline at 17a7874 with this diagnostic branch on
the same OS build. Test cold boot, recovery, sleep/wake and external display
hot plug separately. Check the output image and acceleration as well as boot.

## Installer, Recovery and OTA

By default WEG initialises in normal, Safe Mode and installer/Recovery
boots. Add `-wegnorec` to a separate test EFI to skip `weg.init()` when
Lilu reports the installer/Recovery bit. This affects all GPU vendors.
The kext can still appear loaded. The switch leaves normal and Safe Mode
boots alone unless Lilu also reports the installer bit. Avoid this option
if the installer needs a WEG patch to display an image.

With a DEBUG build and `-wegdbg`, record the WEG boot mode before each
stage. A skip message is logged when the option takes effect. Keep an
independent known-good EFI with the usual configuration.

| Phase | Expected behaviour with -wegnorec |
| --- | --- |
| Normal boot or Safe Mode alone | WEG initialises |
| Recovery or installer identified by Lilu | WEG skips initialisation |
| OTA restart | Follow the reported mode on each boot, even if the volume name changes |
| Final normal boot | WEG initialises again without changing the EFI |

[Lilu 1.7.2](https://github.com/acidanthera/Lilu/blob/1.7.2/Lilu/Sources/kern_start.cpp#L278-L291)
detects installer environments from device tree and RAM disk boot signals.
A later OTA stage can report normal mode, as discussed in
[WEG PR 126](https://github.com/acidanthera/WhateverGreen/pull/126).
This branch does not guess the boot phase from a filename or volume label.
The [Lilu AMDSupport fix](https://github.com/acidanthera/Lilu/pull/102)
is still required. If a normal-classified stage must be tested without
WEG, use the existing `-wegoff` only on a separate temporary boot option.
It disables WEG on every boot using that option. Return to the usual EFI
afterwards. Record initial and final builds and verify acceleration after
the last restart. No OTA was performed as part of the compile-time tests.

## AMDSupport modes

The integration of 8503564 keeps both getConnectorInfo variants in minimal
mode. They handle priority-only setups and automatic CFG_FB_LIMIT even
without a connectors property. On High Sierra and later, start is routed
first. If that fails, skip dependent parser requests. Other AMDSupport
requests (AGDP and TestVRAM) retain their own conditions.

| Configuration | Parser requests when start succeeds |
| --- | --- |
| High Sierra and later, including Tahoe, default | 4 |
| `-radminsupport` | 2 |
| `-raddvi` or `-radfullsupport` | 4 |
| `-radnosupport` | No AMDSupport hooks, including start, AGDP notification and TestVRAM |

Disable takes precedence over full, which takes precedence over minimal.
The separate legacy driver path is unchanged. With two requests, both
translate flags should be zero. Four requests include both translation
hooks. This counts requests, not successful installations.

Compare default and minimal with automatic detection, a priority-only setup
and a known valid override. Check port order, CFG_FB_LIMIT in IORegistry,
secondary display wake and DVI where applicable. Compare against c9c76a1
for original routing order. Full mode still uses the new start-first order.
Do not infer connector buffer capacity from the initial count alone.

The compile-time test in Tests/rad_policy.cpp covers all 16 switch combinations independently of OS version.
It does not test Apple driver symbols, actual routing or display behaviour.

## Connector validation

Based on kodeaqua's [table checks](https://github.com/kodeaqua/WhateverGreen/commit/e01aa5676979b598079072c37481d567eca8249d),
[count checks](https://github.com/kodeaqua/WhateverGreen/commit/ed885c74a3d2897d7d0683b947806f41b12f27c9)
and [parser changes](https://github.com/kodeaqua/WhateverGreen/commit/b0b59819eaf8bed11f368d6082484fa832b7db4c).

The incoming count is treated as an upper bound, following the fork.
This is an assumption about the Apple driver interface, not a measured
allocation size. Compare input and detected counts on each target GPU.
When input is zero, the detected count limits the override. If detection
exceeds a nonzero input, WEG logs the mismatch even in RELEASE and skips
all table access, including priority changes and overrides. The automatic
CFG_FB_LIMIT update still uses the returned count when applicable. Check
the provider in IORegistry and look for a failed property write in the log.
An existing CFG,CFG_FB_LIMIT override still takes precedence.
A mismatched table will have no requested or output record.

For Navi PWM, correlate panel init with driver read and cached read messages.
After wake, reads use the driver until a fresh brightness write associates
the cache with the framebuffer and connection. Record any visible jump.

An explicit count must be a four-byte value from 1 through 255. Without it
the detected count applies. The data must contain exactly that many 16-byte
or 24-byte entries. Invalid overrides leave the driver's count and entries
unchanged. Lists above 255 priority bytes are ignored. An empty priority
list retains the existing type-based ordering.

Missing ATOM tables skip automatic correction. The record parser rejects
non-advancing records and I2C records without a sense byte. The driver
does not supply a total byte length here, so the parser still relies on
the driver for readable storage and termination.

Tests/rad_tables.cpp checks the actual ATOM and connector helpers at
compile time. Use the same hardware and EFI as de8f8b5 when comparing
normal detection, valid overrides, hot plug and sleep/wake. No malformed
firmware or invalid EFI properties are needed for hardware checks.

## Navi displays on Tahoe

Compare against 4a9d40d with the same Lilu version, OS build, SMBIOS,
ports, cables and display settings. These diagnostics do not add support
for new PCI IDs. See the narrow AGDP exception below.

| Setup | Check | Expected evidence |
| --- | --- | --- |
| Supported RX 5000 or RX 6000, one external display | Cold boot and login using existing settings | Compare AGDP selected with AGDP applied in the DEBUG log. Selection alone does not establish success. |
| Two displays | Boot with both attached, reconnect each separately, then repeat with the primary display swapped | Both displays recover the intended mode. Record the physical port and timing framebuffer index when logged. |
| Sleep and wake | Three cycles with both connected, then one with a display disconnected during sleep | Record signal, resolution, refresh rate and any repeated timing fallback per output. |
| RX 5000 with a directly connected internal PWM panel | With an existing working applbkl=3 setup, check low, medium and maximum brightness and repeat after waking | The level should increase smoothly. Check the first read after panel reinitialisation and verify that another output does not report the cached panel value. |

Use a DEBUG build with `-wegdbg` on a test EFI. Collect events after the test.

```sh
log show --last boot --style compact --predicate 'process == "kernel" AND (eventMessage CONTAINS "AGDP" OR eventMessage CONTAINS "AGDC" OR eventMessage CONTAINS "Navi PWM")'
```

Link events 0, 1, 2, 3 and 128 denote insertion, removal, change, MST
change and wake probe. They are visible only when the AMD link callback
is installed and invoked. A wake probe does not establish that the screen
lit up. A timing fallback records the existing WEG decision to set status 2.
No new AGDP flags are required. If comparing an explicit agdpmod setting,
change only that option and record both runs.

The [PWM calculation](https://github.com/kodeaqua/WhateverGreen/commit/b0b59819eaf8bed11f368d6082484fa832b7db4c)
and [symbol check](https://github.com/kodeaqua/WhateverGreen/commit/a882b2a78d34ebe6cc98fb747d9e76742c9dfae5)
are adapted for the opt-in Navi10 path. The code still assumes one internal
panel. It does not provide external monitor brightness control or establish
RX 6000 internal panel compatibility. With incomplete framebuffer hooks the
wrappers defer to the driver. Other AppleBacklight and MCCS patches selected
by applbkl=3 are separate and unchanged.

## RC4 automatic pikera

On non-Apple firmware, the implicit default selects pikera alone on Darwin 25.6
and later 25.x releases for board Mac-AF89B6D9451A490B with one external
1002:73FF C1 GPU (1458:2338) and Intel 8086:3E98 reporting 0x3E980003.
Incomplete or different profiles retain upstream detection. Explicit settings,
including detect, bypass the exception. Use agdpmod=ignore to restore the
previous unpatched AGDP path on this machine.

On 25G342 with a Samsung Odyssey G5, the previous unpatched profile reached
the desktop on HDMI but lost DisplayPort after FileVault. Explicit pikera
worked on two DP boots and one HDMI boot.

### Local RC4 hardware results

On 25G342 with Lilu 1.7.2, local builds of `a2f9cc2` reached the desktop
after FileVault unlock without an agdpmod argument or device property.
Each row represents one boot with one cable connected to the RX 6600 XT.

| Boot | Build | Output | Accepted timing requests | Desktop |
| --- | --- | --- | --- | --- |
| O1 | DEBUG | DP 1.2, HPD_4 | 304/304 | 2560×1440, 59 Hz |
| O2 | DEBUG | HDMI, HPD_3 | 52/52 | 2560×1440, 60 Hz |
| O3 | RELEASE | HDMI, HPD_3 | 52/52 | 2560×1440, 60 Hz |
| O4 | RELEASE | DP 1.2, HPD_4 | 304/304 | 2560×1440, 59 Hz |

Both DEBUG boots reported automatic selection and successful application in
IORegistry. RELEASE boots confirmed video output only. The early selection
message was unavailable. The timing counts include repeated requests.
These tests do not establish reliability on other ports, simultaneous displays,
HDMI wake or CI-built candidates. KIQ timeouts on sleep entry remain open.

With DEBUG and -wegdbg expect `source=default implicit=1 detect=1 native=0 mask=0x8004 wegPatches=requested wegCallback=armed`.
Check for callback observed and pikera applied. Keep a working recovery EFI.

## Native AGDP on Darwin 25.6

Historical behaviour through RC3 and the initial diagnostic RC4 builds.

RC2 keeps the hardware checks below and accepts Darwin 25 minor versions
from 6 onward. Darwin 26 is excluded. This is a policy change only.
Later kernels still need a FileVault display test. The results below
describe the original profile.

On build 25G342, both trials with automatic AGDP lost video after FileVault
unlock. Both trials with `agdpmod=ignore` reached the desktop, with and
without `-radnosupport`. This comparison does not isolate a single AGDP patch.

The phase 13 candidate skips the default vit9696 and pikera pair only for
Darwin 25.6, board Mac-AF89B6D9451A490B, one external GPU (AMD 1002:73FF,
revision C1, subsystem 1458:2338), and built-in Intel 8086:3E98 reporting
framebuffer 0x3E980003. IDs are read from registry properties. A missing
or different ID retains previous detection. AMDSupport routing is independent.

Boot arguments take priority over device properties. Explicit ignore, pikera,
vit9696, cfgmap and detect retain previous behaviour. Explicit detect can
reproduce the black screen. Keep a working Test D boot option available.

Test E uses DEBUG with -wegdbg and no agdpmod argument or property.
Look for "AGDP native policy selected" in kernel logs. Check the loaded
UUID, display mode and AGDC registration. Missing early logs alone cannot
establish which branch ran. Sleep, wake and multi-display use require
separate testing.

### Hardware results on 25G342

One boot per row on the profile above, with Lilu 1.7.2 and DEBUG
`-wegdbg`. Errors count occurrences of "AGDC failed to register with
controller" in the captured kernel logs.

| Test | Revision | Additional WEG arguments | Desktop | AGDC errors |
| --- | --- | --- | --- | ---: |
| A | 6ac2a63 | none | black screen | 4 |
| B | 6ac2a63 | -radnosupport | black screen | 4 |
| C | 6ac2a63 | -radnosupport agdpmod=ignore | online | 0 |
| D | 6ac2a63 | agdpmod=ignore | online | 0 |
| E | b4d9b0a | none | online | 0 |

Test E loaded the expected DEBUG UUID and reproduced D's 2560×1440
output without an explicit AGDP override. The early policy-selection
message was absent from the captured log. The boot result supports the
change, but does not directly confirm the internal branch.

On E the RX 6600 XT passed a Metal compute check (65,536 integer results).
VideoToolbox encoded and decoded 12 synthetic 1280×720 NV12 8-bit frames
per codec (H.264 and HEVC), reporting hardware acceleration and zero errors.
Intel video contexts rose from zero to three during each operation while
AMD VCN counters stayed at zero. This suggests Quick Sync use. The API did
not identify a GPU. These short tests do not establish long-term stability.

### RELEASE follow-up on the same host

Test F reached the desktop on b4d9b0a RELEASE without WEG arguments.
The loaded UUID matched. One boot included three normal sleep cycles
with power-button wake. Each restored 2560×1440 output and passed the
65,536-value Metal check. No new panic report or GPU restart was observed.

| Cycle | KIQ timeouts on entry | WakeTime (s) | AHCI PRT0 / PRT1 (s) | Radeon framebuffer acknowledgement (ms) |
| --- | ---: | ---: | --- | ---: |
| 1 | 1 | 11.246 | 11.103 / 10.977 | 343 |
| 2 | 1 | 11.129 | 10.979 / 10.861 | 344 |
| 3 | 1 | 11.132 | 10.990 / 10.774 | 343 |

Both AHCI ports had rotating disks. Acknowledgements can overlap.
The Radeon KIQ timeout preceded sleep in all three cases.

Before cycle 2 and after cycle 3, VideoToolbox passed 1,800 synthetic
720p frames per codec per run (H.264 and HEVC, hardware encode and decode).
Intel context activity again suggested Quick Sync. These observations cover
one graphics profile and one RELEASE boot. Keep a working fallback EFI.

### Test G without WhateverGreen

The control configuration disabled only the WEG Kernel/Add entry. The
loaded driver list confirmed WEG was absent. The display, Lilu 1.7.2,
OS build and SATA disks matched F. Intel GraphicsSchedulerSelect changed
from 5 to 0. MultiForceWakeSelect remained 1.

| Cycle | KIQ timeouts on entry | WakeTime (s) | AHCI PRT0 / PRT1 (s) | Radeon framebuffer acknowledgement (ms) |
| --- | ---: | ---: | --- | ---: |
| G1 | 1 | 11.202 | 11.036 / 10.763 | 345 |
| G2 | 1 | 11.279 | 10.962 / 11.134 | 343 |

Both wakes restored the display and passed Metal. No GPU restart or new
panic was observed. The timeout occurred without WEG, so it cannot identify
a WEG regression by itself. With one boot per condition, these results
cannot establish performance equivalence or pinpoint the cause of the delay.
No KIQ or SATA workaround is included.

## Other RX 6600 XT boards

The automatic pikera-only selection only covers the tested Gigabyte
1458:2338 board. RC2's `-wegagdpxt` trials for MSI, PowerColor and
Sapphire boards were removed in RC3: they were never validated on hardware.

If another Navi 23 board shows a black screen on Tahoe with an iMac20,2
SMBIOS, try a separate test EFI with `agdpmod=ignore` (or the `agdpmod` device property set to
`ignore`). This disables WEG AGDP patches. Display recovery on other boards remains unverified. Explicit `agdpmod` values,
including `detect`, always take precedence over the automatic selection.

Report the board's subsystem pair, OS build, ports and three sleep/wake
cycles with a DEBUG build. Real hardware evidence is required before adding
a board to the automatic selection.

## AGDP diagnostics (RC4, DEBUG only)

With `-wegdbg` it logs where the choice came
from and what WEG did with it, so a DisplayPort and an HDMI boot can be
compared line by line. The fields and their assignments exist only in DEBUG.

| Line | Meaning |
| --- | --- |
| `AGDP choice source=… implicit=… detect=… native=… mask=… wegPatches=… wegCallback=…` | Once per boot, after the decision. `source` is `boot-arg`, `external-property`, `builtin-property` or `default`. `implicit=1` means no boot-arg or property set `agdpmod`. `detect=1` means the detection branch ran, which explicit `agdpmod=detect` also triggers; only `implicit=1` can select automatic pikera. The legacy `native` field remains zero in this build. `wegPatches=none` means WEG applies no AGDP patch; Apple's policy is then whatever AppleGraphicsDevicePolicy does by itself. `wegCallback=off` means WEG will not run its AGDP callback. |
| `AGDP image callback observed, applying mask=…` | WEG's callback ran for the AppleGraphicsDevicePolicy image. |
| `AGDP image vit9696=applied/failed`, `AGDP image pikera=applied/failed` | Result of each requested byte patch. |

Missing "AGDP image" lines are not proof that the WEG callback did not run:
early kernel messages can be lost. They also do not show whether
AppleGraphicsDevicePolicy loaded; check `kmutil showloaded` for that. To judge
the profile selection, compare `source`, `implicit`, `detect`, `native` and
`wegCallback` on the choice line rather than relying on absent lines. None of these lines say which connector carries the monitor: WEG
decides before connectors are enumerated. Correlate HPD, EDID, DPCD,
validation requests and modesets in user space with the boot time, and do not
infer a timing rejection from absent log lines alone.

Checks on the Gigabyte profile, one boot each: default, `agdpmod=detect`,
`agdpmod=ignore`, `agdpmod=pikera`, `agdpmod=vit9696`, an `agdpmod` property on
the IGPU only (`source=builtin-property`), and a boot-arg together with a
different `agdpmod` property to confirm the boot-arg wins. When counting events
per boot, filter on each line's timestamp: `log show --end` can return lines
seconds past the requested end.

## RC4 DEBUG registry diagnostics

On Darwin 25 with the DEBUG kext and `-wegdbg`, run `python3 Tools/read_tahoe.py`
after login or after recovering video via HDMI in the same boot. The IORegistry
root holds the last observations until reboot. No NVRAM or disk persistence.
Confirm the loaded UUID independently and save each boot's output before restarting.

| Root key | Observation |
| --- | --- |
| WEG-AGDP-Choice | Decision, source, mask and callback configuration |
| WEG-AGDP-Callback | observed when the WEG AGDP image callback runs |
| WEG-AGDP-vit9696 / WEG-AGDP-pikera | Last applied or failed patch result from the patcher |
| WEG-Radeon-Connectors | Last AMDSupport table seen across controllers, before overrides. Up to eight descriptors with type, HPD ID and sense. Unknown capacity or invalid count suppresses descriptor reads. |

Absence is inconclusive. The connector wrapper may never run on a given driver.
A descriptor cannot establish cable presence, link training or active video.
Check those separately with AGDCDiagnose. Reader exit codes are 0 for consistent
AGDP fields, 1 for incomplete observations and 2 for conflicts or a failed patch.
A consistent result does not imply a profile match or successful video.
