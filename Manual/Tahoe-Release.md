# Publishing a Tahoe release candidate

The published RELEASE kext must be the one built by CI. RC2 showed why: the
local RELEASE (Xcode 26.5, UUID E5E0849B…) differed from the CI RELEASE
(Xcode 26.6, UUID 64CC073C…), so CI did not confirm the tested binary.

## Version

`MODULE_VERSION` and `TAHOE_RC` in `WhateverGreen.xcodeproj` are the only
version settings. Everything else derives from them:

| Derived value | Example for RC3 |
| --- | --- |
| `CFBundleVersion` (Info.plist) | `1.7.2b3` |
| Archive prefix (package and verify scripts) | `WhateverGreen-1.7.2-Tahoe-RC3` |
| Release tag (checked by CI) | `1.7.2-Tahoe-RC3` |
| DEBUG boot log (`kern_start.cpp`) | `Tahoe RC3 1.7.2b3 boot …` |

`python3 Tools/tahoe_version.py . tag` prints the expected tag. For the next
candidate change `TAHOE_RC` in all three build configurations; the scripts
refuse a project where they differ.

## Steps

1. Push the candidate commit to `tahoe-dev` and wait for a green CI run.
2. Download the `WhateverGreen-<sha>` artifact of that run. Check
   `SHA256SUMS.txt`, `BUILDS.txt` and `TOOLCHAIN.txt`.
3. Test the exact RELEASE from the push run. Record the loaded UUID and
   the ZIP SHA256. Keep DEBUG labelled as untested unless tested separately.
4. Create a draft prerelease at the same commit with the tag printed by
   tahoe_version.py. Upload both original CI ZIPs and all three manifests.
5. Verify the SHA256 of each uploaded asset against the downloaded files
   before publishing. Retain the run URL. Never replace the tested files
   with a subsequent rebuild, even with the same Xcode version.
