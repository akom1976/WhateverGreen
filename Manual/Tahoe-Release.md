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
3. Test exactly those ZIPs on hardware. Do not test a local build.
4. Create the release with the tag printed by `tahoe_version.py`, on the same
   commit. CI rebuilds it, checks the tag and attaches the ZIPs and manifests.
5. Compare the UUIDs in the release's `BUILDS.txt` with the tested ones. The
   CI toolchain is pinned (Xcode 26.6, MacKernelSDK and Lilu by hash), so they
   should match. If they do not, publish the tested artifact from step 2
   instead and note the mismatch.

A local build is still useful for development. Use Xcode 26.6 to stay close
to CI, but do not publish it.
