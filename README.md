WhateverGreen
=============

[![Tahoe CI](https://github.com/akom1976/WhateverGreen/actions/workflows/main.yml/badge.svg?branch=tahoe-dev)](https://github.com/akom1976/WhateverGreen/actions/workflows/main.yml?query=branch%3Atahoe-dev)

#### Tahoe RC4 development · automatic pikera

RC4 requests only pikera on the [Gigabyte 1458:2338 profile](Manual/Tahoe-Radeon.md#rc4-automatic-pikera).
Local DEBUG and RELEASE builds of `a2f9cc2` reached the desktop after FileVault
unlock on DisplayPort and HDMI in separate boots without an AGDP override.
These results apply to the tested hardware and local binaries. See [DEBUG diagnostics](Manual/Tahoe-Radeon.md#agdp-diagnostics-rc4-debug-only).
Releases carry the CI-built kext ([release process](Manual/Tahoe-Release.md)).
Bundle version 1.7.2b4 sorts below 1.7.2. Replace the test copy completely
and verify the loaded version. Keep RC3 available on a separate boot volume.

#### 1.7.2-Tahoe-RC1 · tested baseline

This [Lilu](https://github.com/acidanthera/Lilu) plugin is based on
[acidanthera/WhateverGreen](https://github.com/acidanthera/WhateverGreen).
RC1 requires Lilu **1.7.2 or newer**. The tested RELEASE binary is from
`b4d9b0a`. Its bundle version remains 1.7.2.

| Tested configuration | Result |
| --- | --- |
| Tahoe 26.7.3 (25G342), iMac20,2, i9-9900K | Reached the desktop after FileVault unlock without WEG arguments |
| RX 6600 XT (1002:73FF C1, subsystem 1458:2338), one 2560×1440 display | Metal compute and three sleep/wake cycles passed |
| Headless UHD 630 (8086:3E98, platform 0x3E980003) | Hardware H.264 and HEVC passed with automatic GPU selection |

The native AGDP exception requires the [exact Darwin 25.6 profile](Manual/Tahoe-Radeon.md#native-agdp-on-darwin-256).
Explicit `agdpmod` settings take precedence. Other profiles follow existing
detection. Laptop panels, multiple displays and other builds remain unverified
for RC1. The feature list below describes the wider project.

Use a separate test EFI with Lilu before WhateverGreen and keep a working
boot option. Start with RELEASE and no WEG arguments. See the
[RC1 notes](Manual/Tahoe-RC1.md), [hardware results](Manual/Tahoe-Radeon.md#hardware-results-on-25g342)
and [Intel test guide](Manual/Tahoe-Intel-Scheduler.md). Experimental
`-igfxkeepsched` can hang boot or wake on Kaby Lake and Coffee Lake.

#### RC1 hardware reports

Use the [hardware report form](Manual/Tahoe-Hardware-Report.md) to compare
RC1 with your working configuration. Pull requests containing a redacted
Markdown report under `Manual/Reports/` should target `tahoe-dev`.
Keep your EFI, identifiers and full logs private.

#### Features

- Fixes boot to black screen on AMD and NVIDIA
- Fixes sleep wake to black screen on AMD
- Fixes boot screen distortion in certain cases
- Fixes transmitter/encoder in autodetected connectors for multimonitor support (`-raddvi`)
- Fixes HD 7730/7750/7770/R7 250/R7 250X initialisation (`radpg=15`)
- Allows tuning of aty_config, aty_properties, cail_properties via ACPI
- Allows enforcing 24-bit mode on unsupported displays (`-rad24`)
- Allows booting without video acceleration (`-radvesa`)
- Allows automatically setting GPU model name or providing it manually for RadeonFramebuffer
- Allows specifying custom connectors via device properties for RadeonFramebuffer
- Allows tuning autodetected connector priority via device properties (HD 7xxx or newer)
- Fixes an issue in AppleGraphicsDevicePolicy.kext so that we could use a MacPro6,1 board-id/model combination,  without the usual hang with a black screen. [Patching AppleGraphicsDevicePolicy.kext](https://pikeralpha.wordpress.com/2015/11/23/patching-applegraphicsdevicepolicy-kext)
- Modifies macOS to recognize NVIDIA's web drivers as platform binaries. This resolves the issue with transparent windows without content, which appear for applications that use Metal and have Library Validation enabled. Common affected applications are iBooks and Little Snitch Network Monitor, though this patch is universal and fixes them all. [NVWebDriverLibValFix](https://github.com/mologie/NVWebDriverLibValFix)
- Injects IOVARendererID into GPU properties (required for Shiki-based solution for non-freezing Intel and/or any discrete GPU)
- For Intel HD digital audio HDMI, DP, Digital DVI (Patches connector-type DP -> HDMI)
- Fixes NVIDIA GPU interface stuttering on 10.13 (official and web drivers)
- Fixes the kernel panic caused by an invalid link rate reported by DPCD on some laptops with Intel IGPU.
- Fixes the infinite loop on establishing Intel HDMI connections with a higher pixel clock rate on Skylake, Kaby Lake and Coffee Lake platforms.
- Implements the driver support for onboard LSPCON chips to enable DisplayPort to HDMI 2.0 output on some platforms with Intel IGPU.
- Enforces complete modeset on non-built-in displays on Kaby Lake and newer to fix booting to black screen.
- Allows non-supported cards to use HW video encoder (`-radcodec`)
- Fixes choppy video playback on Intel Kaby Lake and newer.
- Fixes black screen on Intel HD since 10.15.5.
- Adds workaround for rare force wake timeout panics on Intel KBL and CFL.
- Supports all valid Core Display Clock (CDCLK) freqencies on Intel ICL platforms.
- Fixes the kernel panic caused by an incorrectly calculated amount of DVMT pre-allocated memory on Intel ICL platforms.
- Makes brightness transitions smoother on Intel IVB+ platforms.
- Fixes the short period garbled screen issue after the system boots on Intel ICL platforms.
- Fixes the PWM backlight control of the built-in display that is directly wired to AMD Radeon RX 5000 series graphic cards.
- Fixes the freeze during iGPU initialization that may occur on certain laptops such as Chromebooks on macOS 10.15 and later.

#### Documentation

Read [FAQs](./Manual/) and avoid asking any questions. No support is provided for the time being.

#### Boot arguments

##### Global

| Boot argument 	| DeviceProperties 	| Description 	|
|---	|---	|---	|
| `-cdfon` 			  | `enable-hdmi20`  | Enable HDMI 2.0 patches on iGPU and dGPU (Not implemented for macOS 11+)  |
| `-wegbeta` 		  | N/A 	| Enable WhateverGreen on unsupported macOS versions (26 and below are enabled by default) 	|
| `-wegdbg` 		  | N/A 	| Enable debug printing (available in DEBUG binaries) 	|
| `-wegoff` 		  | N/A 	| Disable WhateverGreen 	|
| `-wegnorec` | N/A | Skip WEG initialisation when Lilu reports installer or Recovery. [OTA limitations](Manual/Tahoe-Radeon.md#installer-recovery-and-ota) |

##### Switch GPU

| Boot argument 	| DeviceProperties 	| Description 	|
|---	|---	|---	|
| `-wegnoegpu` 		| `disable-gpu` property to each GFX0 	| Disable all external GPUs 	|
| `-wegnoigpu` 		| `disable-gpu` property to IGPU 	| Disable internal GPU 	|
| `-wegswitchgpu` | `switch-to-external-gpu` property to IGPU 	| Disable internal GPU when external GPU is installed 	|

##### AMD Radeon

| Boot argument 	| DeviceProperties 	| Description 	|
|---	|---	|---	|
| `-rad24` 			  | N/A 	| Enforce 24-bit display mode 	|
| `-radcodec` 		| N/A 	| Force the spoofed PID to be used in AMDRadeonVADriver 	|
| `-raddvi` 		  | N/A 	| Enable DVI transmitter correction (required for 290X, 370, etc.) 	|
| `-radvesa` 		  | N/A 	| Disable ATI/AMD video acceleration completely 	|
| `-radnosupport` 	| N/A 	| Do not patch AMDSupport at all (emergency switch: connector overrides and `-radvesa` stop working) 	|
| `-radminsupport` 	| N/A 	| Skip optional AMDSupport translation hooks unless `-raddvi` is set (opt-in from 10.13, including Tahoe) 	|
| `-radfullsupport` 	| N/A 	| Keep the default full routing even without `-raddvi`. Overrides `-radminsupport`. `-radnosupport` takes precedence. 	|
| `radpg=15` 		  | N/A 	| Disable several power-gating modes (see [FAQ Radeon](./Manual/FAQ.Radeon.en.md), required for Cape Verde GPUs: Radeon HD 7730/7750/7770/R7 250/R7 250X) 	|

##### Board-id

| Boot argument 	  | DeviceProperties 	| Description 	|
|---	|---	|---	  |
| `agdpmod=ignore` 	| `agdpmod` property to external GPU 	| Disables AGDP patches (`vit9696,pikera` value is usual automatic choice for eligible external GPUs) 	|
| `agdpmod=pikera` 	| `agdpmod` property to external GPU 	| Replaces `board-id` with `board-ix` 	|
| `agdpmod=vit9696` | `agdpmod` property to external GPU 	| Disable check for `board-id` 	|

##### Nvidia

| Boot argument 	  | DeviceProperties 	| Description 	|
|---	|---	|---	  |
| `-ngfxdbg` 		    | N/A 	| Enable NVIDIA driver error logging 	|
| `ngfxcompat=1` 	  | `force-compat` 	| Ignore compatibility check in NVDAStartupWeb 	|
| `ngfxgl=1` 		    | `disable-metal` 	| Disable Metal support on NVIDIA 	|
| `ngfxsubmit=0` 	  | `disable-gfx-submit` 	| Disable interface stuttering fix on 10.13 	|

##### Intel HD Graphics

| Boot argument 	  | DeviceProperties 	| Description 	|
|---	|---	|---	  |
| `-igfxblr` 		    | `enable-backlight-registers-fix` property on IGPU 	| Fix backlight registers on KBL, CFL and ICL platforms 	|
| `-igfxbls` 		    | `enable-backlight-smoother` property on IGPU 	| Make brightness transitions smoother on IVB+ platforms. [Read the manual](./Manual/FAQ.IntelHD.en.md#customize-the-behavior-of-the-backlight-smoother-to-improve-your-experience) 	|
| `-igfxblt` | `enable-backlight-registers-alternative-fix` property on IGPU  | Alternative backlight fix for KBL/CFL on macOS 13.4+. On Tahoe with Darwin 25.6 or later, failed BLT probes can select BLR before any writes. Explicit BLR takes priority. [Read the manual](./Manual/FAQ.IntelHD.en.md#fix-the-3-minute-black-screen-issue-on-cfl-platforms-running-macos-134-or-later) |
| `-igfxcdc` 		    | `enable-cdclk-frequency-fix` property on IGPU 	| Support all valid Core Display Clock (CDCLK) frequencies on ICL platforms. [Read the manual](./Manual/FAQ.IntelHD.en.md#support-all-possible-core-display-clock-cdclk-frequencies-on-icl-platforms) 	 |
| `-igfxdbeo` 		  | `enable-dbuf-early-optimizer` property on IGPU 	| Fix the Display Data Buffer (DBUF) issues on ICL+ platforms. [Read the manual](./Manual/FAQ.IntelHD.en.md#fix-the-issue-that-the-builtin-display-remains-garbled-after-the-system-boots-on-icl-platforms) 	|
| `-igfxdump` 		  | N/A 	| Dump IGPU framebuffer kext to `/var/log/AppleIntelFramebuffer_X_Y` (available in DEBUG binaries) 	|
| `-igfxdvmt` 		  | `enable-dvmt-calc-fix` property on IGPU 	| Fix the kernel panic caused by an incorrectly calculated amount of DVMT pre-allocated memory on Intel ICL platforms 	|
| `-igfxfbdump` 		| N/A 	| Dump native and patched framebuffer table to ioreg at `IOService:/IOResources/WhateverGreen` 	|
| `-igfxhdmidivs` 	| `enable-hdmi-dividers-fix` property on IGPU 	| Fix the infinite loop on establishing Intel HDMI connections with a higher pixel clock rate on SKL, KBL and CFL platforms 	|
| `-igfxi2cdbg` 	  | N/A 	| Enable verbose output in I2C-over-AUX transactions (only for debugging purposes) 	|
| `-igfxlspcon` 	  | `enable-lspcon-support` property on IGPU 	| Enable the driver support for onboard LSPCON chips.<br> [Read the manual](./Manual/FAQ.IntelHD.en.md#lspcon-driver-support-to-enable-displayport-to-hdmi-20-output-on-igpu) 	|
| `-igfxmlr` 		    | `enable-dpcd-max-link-rate-fix` property on IGPU 	| Apply the maximum link rate fix 	|
| `-igfxmpc` 		    | `enable-max-pixel-clock-override` and `max-pixel-clock-frequency` properties on IGPU 	| Increase max pixel clock (as an alternative to patching `CoreDisplay.framework` 	|
| `-igfxnohdmi` 	  | `disable-hdmi-patches` 	| Disable DP to HDMI conversion patches for digital sound 	|
| `-igfxnotelemetryload` | `disable-telemetry-load` property on IGPU  | Disables iGPU telemetry loading that may cause a freeze during startup on certain laptops such as Chromebooks
| `-igfxsklaskbl` 	| N/A 	| Enforce Kaby Lake (KBL) graphics kext being loaded and used on Skylake models (KBL `device-id` and `ig-platform-id` are required. Not required on macOS 13 and above) 	|
| `-igfxtypec` 		 	| N/A 	| Force DP connectivity for Type-C platforms 	|
| `-igfxvesa` 		  | N/A 	| Disable Intel Graphics acceleration 	|
| `igfxagdc=0` 		  | `disable-agdc` property on IGPU 	| Disable AGDC 	|
| `igfxfcms=1` 		  | `complete-modeset` property on IGPU 	| Force complete modeset on Skylake or Apple firmwares 	|
| `igfxhswpf=1` 	  | N/A 	| Force panel fitter modeset on Haswell when the display is garbled on startup 	|
| `igfxfcmsfbs=` 	  | `complete-modeset-framebuffers` property on IGPU 	| Specify indices of connectors for which complete modeset must be enforced. Each index is a byte in a 64-bit word; for example, value `0x010203` specifies connectors 1, 2, 3. If a connector is not in the list, the driver's logic is used to determine whether complete modeset is needed. Pass `-1` to disable.  	|
| `igfxframe=frame` | `AAPL,ig-platform-id` or `AAPL,snb-platform-id` property on IGPU 	| Inject a dedicated framebuffer identifier into IGPU (only for TESTING purposes) 	|
| `-igfxkeepsched` | N/A | Tahoe experiment. Preserve the driver's GraphicsSchedulerSelect, except on Kaby/Coffee Lake outside Apple firmware mode in RC2. [Test guide](Manual/Tahoe-Intel-Scheduler.md) |
| `-igfxnofwake` | N/A | Tahoe experiment. Skip WEG's ForceWake workaround and leave MultiForceWakeSelect unchanged. [Test guide](Manual/Tahoe-Intel-Scheduler.md) |
| `igfxfw=2` 		    | `igfxfw` property on IGPU 	| Force loading of Apple GuC firmware 	|
| `igfxgl=1` 		    | `disable-metal` 	| Disable Metal support on Intel 	|
| `igfxmetal=1` 	  | `enable-metal` 	| Force enable Metal support on Intel for offline rendering 	|
| `igfxonln=1` 		  | `force-online` property on IGPU 	| Force online status on all displays 	|
| `igfxonlnfbs=MASK`| `force-online-framebuffers` property on IGPU 	| Specify indices of connectors for which online status is enforced. Format is similar to `igfxfcmsfbs` 	|
| `igfxpavp=1` 		  | `igfxpavp` property on IGPU 	| Force enable PAVP output 	|
| `igfxrpsc=1` 		 	| `rps-control` property on IGPU 	| Enable RPS control patch (improves IGPU performance) 	|
| `igfxsnb=0` 		  | N/A 	| Disable IntelAccelerator name fix for Sandy Bridge CPUs 	|

##### Backlight

| Boot argument 	| DeviceProperties 	| Description 	|
|---	|---	|---	|
| `applbkl=3` 		| `applbkl` property 	| Enable PWM backlight control of AMD Radeon RX 5000 series graphic cards [read here.](./Manual/FAQ.Radeon.en.md) 	|
| `applbkl=0` 		| `applbkl` property on IGPU 	| Disable AppleBacklight.kext patches for IGPU. <br>In case of custom AppleBacklight profile [read here](./Manual/FAQ.OldPlugins.en.md) 	|

##### 2nd Boot stage

| Boot argument 	| DeviceProperties 	| Description 	|
|---	|---	|---	|
| `gfxrst=1` 		  | N/A 	| Prefer drawing Apple logo at 2nd boot stage instead of framebuffer copying 	|
| `gfxrst=4` 		  | N/A 	| Disable framebuffer init interaction during 2nd boot stage 	|

##### Misc

| Boot argument 	| DeviceProperties 	| Description 	|
|---	|---	|---	|
| `wegtree=1` 		| `rebuild-device-tree` property 	| Force device renaming on Apple FW 	|

#### Credits

- [Apple](https://www.apple.com) for macOS
- [AMD](https://www.amd.com) for ATOM VBIOS parsing code
- [The PCI ID Repository](http://pci-ids.ucw.cz) for multiple GPU model names
- [Andrey1970AppleLife](https://github.com/Andrey1970AppleLife) for [FAQs](./Manual/)
- [FireWolf](https://github.com/0xFireWolf/) for the DPCD maximum link rate fix, infinite loop fix for Intel HDMI connections, LSPCON driver support, Core Display Clock frequency fix for ICL platforms, DVMT pre-allocated memory calculation fix for ICL platforms, Backlight Smoother for IVB+ platforms, Display Data Buffer fix for ICL platforms, and Backlight Registers Alternative Fix.
- [Floris497](https://github.com/Floris497) for the CoreDisplay [patches](https://github.com/Floris497/mac-pixel-clock-patch-v2)
- [Fraxul](https://github.com/Fraxul) for original CFL backlight patch
- [headkaze](https://github.com/headkaze) for Intel framebuffer patching code and CFL backlight patch improvements
- [hieplpvip](https://github.com/hieplpvip) for initial AppleBacklight patching plugin
- [igork](https://applelife.ru/members/igork.564/) for power-gating patch discovery and various FP research
- [lvs1974](https://applelife.ru/members/lvs1974.53809) for continuous implementation of Intel and NVIDIA fixing code
- [mologie](https://github.com/mologie/NVWebDriverLibValFix) for creating NVWebDriverLibValFix.kext which forces macOS to recognize NVIDIA's web drivers as platform binaries
- [PMheart](https://github.com/PMheart) for CoreDisplay patching code and Intel fix backporting
- [RehabMan](https://github.com/RehabMan) for various enhancements
- [RemB](https://applelife.ru/members/remb.8064/) for continuing sleep-wake research and finding the right register for AMD issues
- [Vandroiy](https://applelife.ru/members/vandroiy.83653/) for maintaining the GPU model detection database
- [YungRaj](https://github.com/YungRaj) and [syscl](https://github.com/syscl) for Intel fix backporting
- [vit9696](https://github.com/vit9696) for writing the software and maintaining it
