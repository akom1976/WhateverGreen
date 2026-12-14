# Radeon diagnostics on macOS Tahoe

Use a separate test EFI and keep a working boot option. Record the OS build,
GPU PCI ID, display ports, boot phase, WEG commit and loaded Lilu version.
Start with Lilu 1.7.2 and a DEBUG build of WhateverGreen with `-wegdbg`.
Keep the GPU properties and other plugins unchanged between comparisons.
This patch adds logging only. It does not change routing or connector policy.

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

The separate experiment at 8503564 enables minimal routing on Tahoe.
Its connector condition considers explicit connectors and DVI, but a
priority-only configuration can also require the connector callback.
Test a known working priority-only setup before considering that change.
Also compare automatic detection, an existing valid explicit override and
a secondary monitor. Check that the selected port and wake behaviour match.
Do not infer buffer capacity from the initial connector count alone.
