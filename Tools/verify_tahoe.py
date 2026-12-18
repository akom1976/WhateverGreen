"""Verify both archives from one checkout and stage just the tested inputs."""
import hashlib
from pathlib import Path
import plistlib
import shutil
import subprocess
import sys
import tempfile
import zipfile

import tahoe_version

build, out = map(Path, sys.argv[1:])
version = tahoe_version.read('.')
revision = subprocess.check_output(['git', 'rev-parse', 'HEAD'], text=True).strip()
out.mkdir(parents=True, exist_ok=True)
binary = 'WhateverGreen.kext/Contents/MacOS/WhateverGreen'
info = 'WhateverGreen.kext/Contents/Info.plist'
sums, manifests = [], []
for variant in ('Debug', 'Release'):
    stem = f"{version['stem']}-{revision[:7]}-{variant.upper()}"
    src = build / variant / (stem + '.zip')
    digest = hashlib.sha256(src.read_bytes()).hexdigest()
    line = f'{digest}  {src.name}'
    if src.with_suffix('.sha256').read_text().strip() != line:
        raise ValueError('Checksum mismatch')
    with zipfile.ZipFile(src) as z, tempfile.TemporaryDirectory() as temp:
        if sorted(z.namelist()) != sorted([binary, info, 'BUILD.txt', 'LICENSE.txt']) or z.testzip():
            raise ValueError('Invalid ZIP layout or CRC')
        meta = plistlib.loads(z.read(info))
        if (meta['CFBundleVersion'] != version['bundle'] or meta['OSBundleLibraries']['as.vit9696.Lilu'] != '1.7.2'
                or meta['CFBundleIdentifier'] != 'as.vit9696.WhateverGreen'):
            raise ValueError('Wrong kext version or dependency')
        data = z.read(binary)
        if not (z.getinfo(binary).external_attr >> 16 & 0o111) or b'/Users/' in data:
            raise ValueError('Check executable permissions and compiler paths')
        for key in (b'WEG-AGDP-Choice', b'WEG-AGDP-Callback', b'WEG-AGDP-vit9696',
                    b'WEG-AGDP-pikera', b'WEG-Radeon-Connectors'):
            if (key in data) != (variant == 'Debug'):
                raise ValueError(f'Unexpected diagnostic key state: {key}')
        if ((b'AGDP complete=' in data) != (variant == 'Debug')
                or (b'AGDP choice source=' in data) != (variant == 'Debug')
                or b'AGDP pikera-only policy selected' not in data
                or b'ignoring -igfxkeepsched' not in data or b'-wegagdpxt' in data):
            raise ValueError('Wrong policy or configuration')
        path = Path(temp) / 'WhateverGreen'
        path.write_bytes(data)
        uuid = subprocess.check_output(['dwarfdump', '--uuid', str(path)], text=True).split()
        if uuid[2] != '(x86_64)' or z.read('BUILD.txt').decode().split() != [
                revision, variant.upper(), uuid[1], meta['CFBundleVersion'], revision[:7]]:
            raise ValueError('Wrong build manifest')
        manifests.append(z.read('BUILD.txt').decode())
    shutil.copyfile(src, out / src.name)
    sums.append(line)
    print(line, uuid[1])
(out / 'SHA256SUMS.txt').write_text('\n'.join(sums) + '\n')
(out / 'BUILDS.txt').write_text(''.join(manifests))
