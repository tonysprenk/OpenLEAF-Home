import json
import unittest
from pathlib import Path

from tools.coverage import coverage


class CoverageTests(unittest.TestCase):
    def setUp(self):
        self.extents = json.loads(Path(__file__).with_name("synthetic-map.json").read_text())

    def test_complete_comparison_does_not_mean_complete_coverage(self):
        self.assertEqual(coverage(self.extents, 67108864), dict(
            top_layer=66322432, backing=786432, unallocated=0, total=67108864))

    def test_absent_extent_and_explicit_zero(self):
        self.extents[0].update(present=False, zero=True)
        self.extents[1].update(data=False, zero=True)
        self.extents[2].update(depth=2)
        self.assertEqual(coverage(self.extents, 67108864), dict(
            top_layer=66322432, backing=393216, unallocated=393216, total=67108864))

    def test_reject_incomplete_or_ambiguous_maps(self):
        for size in (0, 67108863, 67108865):
            with self.assertRaises(ValueError):
                coverage(self.extents, size)
        for key, bad in (("start", 393217), ("start", 393215), ("length", 0),
                         ("depth", -1), ("depth", False), ("present", 1)):
            with self.subTest(key=key, bad=bad), self.assertRaises(ValueError):
                coverage([self.extents[0], dict(self.extents[1], **{key: bad}),
                          self.extents[2]], 67108864)
        del self.extents[0]["present"]
        with self.assertRaises(ValueError):
            coverage(self.extents, 67108864)
