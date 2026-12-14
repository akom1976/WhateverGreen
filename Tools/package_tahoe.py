"""Package an unsigned Tahoe candidate without Xcode metadata or local paths."""
import hashlib
import os
from pathlib import Path
import plistlib
import subprocess
import zipfile

import tahoe_version


def git(*args):
    return subprocess.check_output(['git', *args], cwd=root, text=True).strip()


root = Path(os.environ['SOURCE_ROOT'])
out = Path(os.environ['TARGET_BUILD_DIR'])
variant = os.environ['CONFIGURATION'].upper()
version = tahoe_version.read(root)
if os.environ.get('TAHOE_RC', str(version['rc'])) != str(version['rc']):
    raise ValueError('TAHOE_RC build setting differs from the project file')
try:
    revision = git('rev-parse', 'HEAD')
    dirty = git('status', '--porcelain', '--', 'WhateverGreen', 'WhateverGreen.xcodeproj/project.pbxproj',
                'Tools/package_tahoe.py', 'Tools/tahoe_version.py', 'LICENSE.txt')
except (OSError, subprocess.CalledProcessError):
    revision, dirty = 'local', ''
short = revision[:7] + ('-dirty' if dirty else '')
name = version['stem'] + '-' + short + '-' + variant
bundle = 'WhateverGreen.kext/Contents/'
binary = bundle + 'MacOS/WhateverGreen'
info = bundle + 'Info.plist'
meta = plistlib.loads((out / info).read_bytes())
if (meta['CFBundleVersion'] != version['bundle'] or meta['CFBundleIdentifier'] != 'as.vit9696.WhateverGreen'
        or meta['OSBundleLibraries']['as.vit9696.Lilu'] != '1.7.2'):
    raise ValueError('Unexpected bundle metadata')
if variant == 'RELEASE':
    subprocess.run(['strip', '-x', str(out / binary)], check=True)
uuid = subprocess.check_output(['dwarfdump', '--uuid', str(out / binary)], text=True).split()[1]
manifest = f'{revision} {variant} {uuid} {meta["CFBundleVersion"]} {short}\n'
archive = out / (name + '.zip')
with zipfile.ZipFile(archive, 'w') as z:
    for path, data in [(binary, (out / binary).read_bytes()), (info, (out / info).read_bytes()),
                       ('LICENSE.txt', (root / 'LICENSE.txt').read_bytes()), ('BUILD.txt', manifest.encode())]:
        entry = zipfile.ZipInfo(path)
        entry.external_attr = (0o100755 if path == binary else 0o100644) << 16
        z.writestr(entry, data, compress_type=zipfile.ZIP_DEFLATED)
digest = hashlib.sha256(archive.read_bytes()).hexdigest()
(out / (name + '.sha256')).write_text(f'{digest}  {archive.name}\n')
print(manifest, digest)
