"""Read only the current boot's WEG properties. Exit 1 for missing data, 2 for conflicts."""
import re
import subprocess
import sys

KEYS = ('AGDP-Choice', 'AGDP-Callback', 'AGDP-vit9696', 'AGDP-pikera', 'Radeon-Connectors')


def read(text):
    return {k: v for k, v in re.findall(r'"WEG-([A-Za-z0-9-]+)"\s*=\s*"([^"]*)"', text)
            if k in KEYS}


def check(props):
    line = props.get('AGDP-Choice', '')
    fields = dict(re.findall(r'(\w+)=(\S+)', line))
    if not line.startswith('AGDP choice ') or not all(k in fields for k in
            ('source', 'implicit', 'detect', 'native', 'mask', 'wegPatches', 'wegCallback')):
        return 1
    try:
        mask = int(fields['mask'], 16)
    except ValueError:
        return 1
    # Final masks must include SET and may contain only resolved patch bits.
    if (mask & ~0xE) != 0x8000:
        return 2
    if fields['source'] not in ('default', 'boot-arg', 'external-property', 'builtin-property'):
        return 2
    if any(fields[k] not in ('0', '1') for k in ('implicit', 'detect', 'native')):
        return 2
    if fields['native'] == '1' and (mask != 0x8000 or fields['source'] != 'default'
                                    or fields['implicit'] != '1' or fields['detect'] != '1'):
        return 2
    callback = props.get('AGDP-Callback')
    results = [(mask & bit, props.get('AGDP-' + name)) for bit, name in [(2, 'vit9696'), (4, 'pikera')]]
    if fields['wegCallback'] != ('armed' if mask & 14 else 'off'):
        return 2
    if fields['wegPatches'] != ('requested' if mask & 14 else 'none'):
        return 2
    if callback and not mask & 14 or any(v and (not bit or v == 'failed') for bit, v in results):
        return 2
    if mask & 14 and callback != 'observed' or any(bit and v != 'applied' for bit, v in results):
        return 1
    return 0


if __name__ == '__main__':
    data = subprocess.check_output(['/usr/sbin/ioreg', '-l', '-w0', '-d1'], text=True, errors='replace')
    props = read(data)
    for name in KEYS:
        print(name, props.get(name, 'unobserved'))
    status = check(props)
    print(('AGDP consistent', 'AGDP incomplete', 'AGDP conflict or patch failure')[status])
    sys.exit(status)
