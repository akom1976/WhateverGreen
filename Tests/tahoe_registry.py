"""Run from repository root with python3 -m unittest discover -s Tests -p tahoe_registry.py."""
import unittest
from Tools.read_tahoe import read, check

native = 'AGDP choice source=default implicit=1 detect=1 native=1 mask=0x8000 wegPatches=none wegCallback=off'
patch = 'AGDP choice source=boot-arg implicit=0 detect=0 native=0 mask=0x8004 wegPatches=requested wegCallback=armed'


class Registry(unittest.TestCase):
    def test_auto_pikera(self):
        choice = 'AGDP choice source=default implicit=1 detect=1 native=0 mask=0x8004 wegPatches=requested wegCallback=armed'
        p = {'AGDP-Choice': choice, 'AGDP-Callback': 'observed'}
        self.assertEqual(check(p), 1)
        p['AGDP-pikera'] = 'applied'
        self.assertEqual(check(p), 0)
        p['AGDP-vit9696'] = 'applied'
        self.assertEqual(check(p), 2)

    def test_native(self):
        p = read(f'  "WEG-AGDP-Choice" = "{native}"\n "Serial" = "private"')
        self.assertEqual(p, {'AGDP-Choice': native})
        self.assertEqual(check(p), 0)

    def test_unexpected(self):
        self.assertEqual(check({'AGDP-Choice': native, 'AGDP-Callback': 'observed'}), 2)
        self.assertEqual(check({'AGDP-Choice': native, 'AGDP-vit9696': 'applied'}), 2)

    def test_missing(self):
        for line in ['', 'AGDP choice source=default', patch]:
            self.assertEqual(check({'AGDP-Choice': line}), 1)

    def test_result(self):
        for value, expected in [('failed', 2), ('applied', 0)]:
            p = {'AGDP-Choice': patch, 'AGDP-Callback': 'observed', 'AGDP-pikera': value}
            self.assertEqual(check(p), expected)
