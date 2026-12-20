"""Small ROM-free checks for the joins and bounds used in the cartridge census."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import census_chips as chips
from census_storage import union, complement


class CartridgeCoverage(unittest.TestCase):
    def test_overlap(self):
        ranges = union([(5, 6), (0, 3), (2, 4), (7, 7), (0, 2), (6, 8)], 10)
        self.assertEqual(ranges, [(0, 4), (5, 8)])
        self.assertEqual(list(complement(ranges, 10)), [(4, 5), (8, 10)])
        with self.assertRaises(ValueError):
            union([(5, 11)], 10)

    def setUp(self):
        self.trace = ['@pool 0 1 0', '@pool 1 1 0', '@pool 2 555 1',
                      '@pool 3 1 0', '@pool 3 555 1']
        for n in range(1, 20):
            self.trace += [f'@layer 42 {n} 3 3 3 50 0 0', '@md 1', '@shop 555']
        self.trace += ['@flame 789']

    def test_placements(self):
        _, pools, layers, _ = chips.trace(self.trace, 1)
        seen = chips.placements(layers, pools)
        self.assertEqual(seen[1]['counts']['md'], 19)
        self.assertEqual(seen[555]['first']['shop'], dict(seed=42, depth=1, area=3))
        self.assertEqual(seen[789]['first']['flame']['depth'], 19)
        with self.assertRaises(ValueError):
            chips.placements([dict(layers[0], md=[789])], pools)

    def test_shared_dark_rewards(self):
        for source, target, route in ((223, 534, 'dark_navi'), (303, 730, 'flame')):
            row = dict(source=source, run_id=target, library_class=1, registry='same', dark=True)
            self.assertEqual(chips.route('bn5', row, {'bn5': set()}, set(), {303}), route)

    def test_reject_incomplete_or_duplicate_catalogues(self):
        for bad in (self.trace[1:4] + self.trace[5:], self.trace + ['@pool 3 555 1'], self.trace[:-4]):
            with self.assertRaises(ValueError):
                chips.trace(bad, 1)


if __name__ == '__main__':
    unittest.main()
