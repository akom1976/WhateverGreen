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
| error | Patcher error at the sampling point. It may reflect previous work or have been cleared. Zero is not proof of success. |
| input / property / atom | Incoming count, presence of the connectors property and presence of an ATOM context. The shared helper can also run on legacy drivers. |
| requested / original | Raw connector-count before conversion to the driver's byte-sized count. A request is not proof of a successful copy. Check the existing installed or invalid-size message. |
| priority entries / output | Priority list length used by the driver path and final count. Neither measures active displays. |

## Comparison plan

Compare the upstream baseline at 17a7874 with this diagnostic branch on
the same OS build. Test cold boot, recovery, sleep/wake and external display
hot plug separately. Check the output image and acceleration as well as boot.

## AMDSupport modes

The integration of 8503564 keeps both getConnectorInfo variants in minimal
mode. They handle priority-only setups and automatic CFG_FB_LIMIT even
without a connectors property. On High Sierra and later, start is routed
first. If that fails, skip dependent parser requests. Other AMDSupport
requests (AGDP and TestVRAM) retain their own conditions.

| Configuration | Parser requests when start succeeds |
| --- | --- |
| Tahoe or newer, default | 2 |
| High Sierra through Sequoia, default | 4 |
| `-radminsupport` | 2 |
| `-raddvi` or `-radfullsupport` | 4 |
| `-radnosupport` | No AMDSupport hooks, including start, AGDP notification and TestVRAM |

Disable takes precedence over full, which takes precedence over minimal.
The separate legacy driver path is unchanged. With two requests, both
translate flags should be zero. Four requests include both translation
hooks. This counts requests, not successful installations.

Compare default and full with automatic detection, a priority-only setup
and a known valid override. Check port order, CFG_FB_LIMIT in IORegistry,
secondary display wake and DVI where applicable. Compare against c9c76a1
for original routing order. Full mode still uses the new start-first order.
Do not infer connector buffer capacity from the initial count alone.

The compile-time test in Tests/rad_policy.cpp covers all 32 input combinations.
It does not test Apple driver symbols, actual routing or display behaviour.
