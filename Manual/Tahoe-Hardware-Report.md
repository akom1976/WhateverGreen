# WhateverGreen 1.7.2-Tahoe-RC1 hardware report

Copy this form and fill in the fields you can verify. Mark untested items as untested. Remove serial numbers, UUIDs of personal devices, account names, network addresses, EDIDs and paths. Do not attach a whole EFI, config.plist, system report or unfiltered logs.

## System
- macOS version and build, Darwin version:
- OpenCore, Lilu and WEG versions, RELEASE or DEBUG:
- WEG binary UUID from kmutil (optional):
- CPU, SMBIOS model and board model:
- GPU models, PCI IDs, revision and subsystem IDs:
- Intel platform ID and headless status:
- Displays, cables, ports, resolution and refresh rate:
- Graphics boot arguments and GPU property overrides only:

## Comparison
Use a separate test EFI and keep a known working boot option. Stop on a panic or persistent black screen. Do not force a failing configuration to reproduce a fault.

| Check | Previous working setup | RC1 |
| --- | --- | --- |
| FileVault unlock and login | | |
| Display and Metal | | |
| H.264 / HEVC hardware acceleration | | |
| Sleep and wake, successful cycles / attempts | | |
| Display state and wake time | | |
| KIQ messages at sleep entry | | |
| AGDC registration failures, GPU resets, panic | | |

## Observations
- Expected and observed behaviour:
- Reproduction steps and frequency:
- Time of event relative to login, sleep or wake:
- Short redacted log excerpts:
- Recovery steps and outcome:

If the fork has Issues disabled, use an existing contact channel with the maintainer or submit a pull request containing only this redacted report under Manual/Reports/ with a descriptive hardware filename. Public reports are visible to everyone.
