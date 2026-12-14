"""Single source for the Tahoe candidate version: MODULE_VERSION and TAHOE_RC in the Xcode project."""
from pathlib import Path
import re


def read(root):
    text = (Path(root) / 'WhateverGreen.xcodeproj' / 'project.pbxproj').read_text()
    modules = set(re.findall(r'\bMODULE_VERSION = ([0-9.]+);', text))
    candidates = set(re.findall(r'\bTAHOE_RC = ([0-9]+);', text))
    if len(modules) != 1 or len(candidates) != 1:
        raise ValueError(f'Inconsistent MODULE_VERSION {modules} or TAHOE_RC {candidates}')
    module, rc = modules.pop(), int(candidates.pop())
    return {
        'module': module,
        'rc': rc,
        'bundle': f'{module}b{rc}',              # CFBundleVersion
        'stem': f'WhateverGreen-{module}-Tahoe-RC{rc}',  # archive name prefix
        'tag': f'{module}-Tahoe-RC{rc}',
    }


if __name__ == '__main__':
    import sys
    print(read(sys.argv[1] if len(sys.argv) > 1 else '.')[sys.argv[2] if len(sys.argv) > 2 else 'tag'])
