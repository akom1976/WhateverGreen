# Intel scheduler experiments on Tahoe

These boot arguments target Darwin 25 and integrated graphics for which
WEG enables GuC firmware handling. They do not enable an unsupported GPU.
Both are optional. Keep an independent working boot option. Preserving
driver defaults can reintroduce hangs or wake problems on systems that
need WEG's usual workarounds.

**Kaby Lake and Coffee Lake:** preserving the scheduler can hang boot or
wake when WEG would normally override it, including on headless systems.
RC1 only warns. RC2 ignores `-igfxkeepsched` on these CPUs outside Apple firmware mode. Do not force igfxfw=2 as a precaution.
[Issue 748](https://github.com/acidanthera/bugtracker/issues/748) describes
a laptop wake problem. It does not establish a cause for desktop panics.

| Boot arguments | GraphicsSchedulerSelect | WEG ForceWake workaround |
| --- | --- | --- |
| Neither | Existing firmware policy | Existing platform policy |
| `-igfxkeepsched` | Preserve driver value subject to the RC2 guard | Existing platform policy |
| `-igfxnofwake` | Existing firmware policy | Skip hook and preserve MultiForceWakeSelect |
| Both | Preserve driver value | Skip hook and preserve MultiForceWakeSelect |

Preserve means no write, including when a key is absent. Neither switch
sets a property to zero. They do not disable Intel acceleration or other
WEG patches. The native driver still handles ForceWake when WEG steps aside.
The existing workaround is intended to address timeouts on some platforms.

## Scheduler and firmware

GuC policy and scheduler selection are coupled in WEG. On Tahoe the
existing host path requests 5, the generic path requests 4 and the Apple
path leaves the key alone. With automatic configuration WEG selects the
Apple path for Apple firmware and the host path otherwise. The existing
`igfxfw` boot argument takes precedence over the IGPU property.
`-igfxkeepsched` suppresses the scheduler write unless the RC2 guard applies. It does not force any firmware to load. Do not mix `igfxfw` changes
into the first comparison. These properties alone cannot identify running
firmware or prove a cause of a kernel panic.

## Reading the result

Use the DEBUG build with `-wegdbg` and Lilu 1.7.2 or newer. After login:

```sh
kmutil showloaded | grep -Ei 'Lilu|WhateverGreen|AppleIntelKBLGraphics'
log show --last boot --style compact --predicate 'process == "kernel" AND eventMessage CONTAINS "IGSched"'
ioreg -r -c IntelAccelerator -d 1 -l -w0 | grep '"Development"'
```

- The plan records framebuffer ID, connectorless mode, resolved firmware
  mode, requested switches, planned scheduler override and ForceWake intent.
  An override of 0 means no write. The firmware mode is logged even when
  the scheduler override is suppressed.
- Before and after refer to the WEG dictionary operation inside the
  accelerator start wrapper, before Apple's original start method runs.
  An unavailable value is distinct from a numeric zero. WEG does not
  add a start hook just for logging. These lines can therefore be absent.
- The hook installation message confirms successful routing. Shared
  dependency failures can disable the workaround after the initial plan.
  A value of 1 in MultiForceWakeSelect alone cannot identify the hook.
- Check IORegistry again after login. Other drivers can change properties.

## Comparison

First collect a baseline on a working EFI. On a separate test EFI compare
the same DEBUG build with neither switch, then ForceWake opt-out alone.
Return to the baseline before testing scheduler preservation alone last.
Only consider a combined trial if both isolated runs were stable. Keep hardware, SMBIOS, display settings, Lilu and other arguments
fixed. Record boot build, time to login, Development values, H.264 and HEVC
results, and sleep/wake separately. Stop at the first new panic or loss of
display and restore the working boot option. Do not assume the tests below
validate any specific hardware.

[Compile-time tests](../Tests/igfx_scheduler.cpp) cover the policy matrix
and simulated failures of each dictionary write. The tests do not load a
kext, run Apple firmware or exercise a physical GPU.
