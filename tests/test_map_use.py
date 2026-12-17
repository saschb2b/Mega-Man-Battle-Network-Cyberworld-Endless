"""Small synthetic maps for tools/map_use.py, without game assets."""
import sys
import tempfile
import unittest
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import map_use  # noqa: E402


class MapUse(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.directory = Path(tmp.name)

    def test_grid_reflection_and_atlas_annotations(self):
        src = self.directory / 'source.txt'
        layer = self.directory / 'cells.txt'
        src.write_text('aP.\nb..\nb..\n(rows from A 4 down, columns from B -3)\n')
        layer.write_text(' 10 ASb\n 11 P.*\n 12 ...\n(x from 3)\n')
        self.assertEqual(map_use.neighbourhoods(src, True), map_use.neighbourhoods(layer, False))
        src.write_text('a1\n')
        self.assertFalse(map_use.neighbourhoods(src, True))

    def test_outlines_keep_third_surfaces_and_span_beyond_a_neighbour(self):
        src = self.directory / 'source.txt'
        layer = self.directory / 'cells.txt'
        src.write_text('a1a\n')
        layer.write_text(' 10 p\n 11 s\n 12 b\n')
        outline = map_use.neighbourhoods(src, True, outline=True)
        self.assertEqual(outline, map_use.neighbourhoods(layer, False, outline=True))
        self.assertEqual(sum(outline.values()), 3)
        self.assertTrue(all(pattern.count('#') == 3 for pattern in outline))
        layer.write_text(' 10 p\n 11 s\n 12 .\n')
        self.assertFalse(outline.keys() & map_use.neighbourhoods(layer, False, outline=True).keys())

    def test_whole_groups_and_sky(self):
        sky = (40, 40, 48)
        ids = {bytes(sky) * 64: 0}
        path = self.directory / 'map.png'
        image = Image.new('RGB', (24, 16), sky)
        image.save(path)
        self.assertFalse(map_use.patches(path, ids))
        image.putpixel((0, 0), (1, 2, 3))
        image.save(path)
        groups = map_use.patches(path, ids)
        self.assertEqual(groups, {(1, 0, 0, 0): 1})
        self.assertFalse(groups.keys() & map_use.patches(path, ids, True).keys())
        image.putpixel((23, 0), (1, 2, 3))
        image.save(path)
        self.assertEqual(map_use.patches(path, ids), map_use.patches(path, ids, True))

    def test_repeated_matches_count_once_per_position(self):
        self.assertEqual(map_use.share({'a': 3, 'b': 1}, {'a'}), '75.0%')
        self.assertEqual(map_use.share({}, set()), '—')
        html = map_use.missing('90:0', {'a...b....', 'aaaaabbbb'}, {'aaaaabbbb'})
        self.assertIn('1 of 2', html)
        self.assertIn('a..<br>.b.<br>...', html)

    def test_parallel_streets(self):
        floor = {(x, y) for x in range(9) for y in range(5) if y % 2 == 0 or x % 2}
        self.assertEqual(map_use.street_spans(floor), [9, 9])
        floor.remove((4, 0))
        self.assertEqual(map_use.street_spans(floor), [9])
        floor.add((4, 3))
        self.assertFalse(map_use.street_spans(floor))
        self.assertFalse(map_use.street_spans({(x, y) for x in range(9) for y in range(3)}))

    def test_square_links(self):
        path = self.directory / 'squares.txt'
        rows = ['PPP.PPP.PPP', 'P6PbPPPbaaa', 'PPP.PPP.PPP']
        path.write_text('\n'.join(rows))
        self.assertEqual(map_use.square_links(path, True), (3, 2))
        path.write_text(''.join(f'{i} {"".join(row)}\n' for i, row in enumerate(zip(*rows))))
        self.assertEqual(map_use.square_links(path, False), (3, 2))
        path.write_text('aaa.aaa\naaa.aaa\naaa.aaa\n')
        self.assertEqual(map_use.square_links(path, True), (2, 0))
        path.write_text('aaabaaa\naaabaaa\naaa.aaa\n')
        self.assertEqual(map_use.square_links(path, True), (0, 0))

    def test_square_strings(self):
        path = self.directory / 'strings.txt'
        pair = ['aaa.aaa', 'aaabaaa', 'aaa.aaa']
        path.write_text('\n'.join(row + '...' + row for row in pair))
        self.assertEqual(map_use.square_strings(map_use.square_graph(path, True)[1]), [2, 2])
        path.write_text('\n'.join(pair + ['.b...b.'] + pair))
        self.assertEqual(map_use.square_strings(map_use.square_graph(path, True)[1]), [4])

    def test_hub_sides(self):
        path = self.directory / 'sides.txt'
        path.write_text('.PPP.PPP.\nbPPPbPPPb\n.PPP.PPP.\n......b..\n.....bb..\n')
        self.assertEqual(map_use.hub_counts(path, True), (2, 1, 5, 2))
        path.write_text('aaa.\naaab\naaab\n')
        self.assertEqual(map_use.hub_counts(path, True), (0, 0, 0, 0))

    def test_common_pattern_can_be_present_but_scarce(self):
        original = {'b.bbbbb.b': 8, '....b....': 1, '...bbb...': 1}
        sample = {'b.bbbbb.b': 10, '...bbb...': 90}
        html = map_use.scarce(original, sample)
        self.assertIn('8 (80.00%)<br>10 (10.00%)', html)
        self.assertLess(html.index('b.b<br>bbb<br>b.b'), html.index('...<br>.b.<br>...'))
        self.assertNotIn('...<br>bbb<br>...', html)
        self.assertFalse(map_use.scarce(original, {}))
        self.assertFalse(map_use.scarce({}, sample))
        self.assertFalse(map_use.scarce(original, {k: v * 3 for k, v in original.items()}))

    def test_bridge_does_not_count_as_ground(self):
        atlas = self.directory
        (atlas / 'report.txt').write_text('biome 0 layout -1 (test) depth 3 seed 8: signature plaza, coordinates 42\n')
        (atlas / 'lent.txt').write_text('lent 0 map 90:1: both\nplanes 0 map 90:1: 0/4 ground, 4/4 bridge and ramps\n')
        name = 'b00_l-1_d3_s8'
        (atlas / f'cells_{name}.txt').write_text(' 10 ab\n')
        front = Image.new('RGB', (16, 16), 'red')
        front.save(atlas / f'{name}.png')
        for tag in ('', '_z64'):
            stem = 'b00_90_1' + tag
            (atlas / f'src_{stem}.txt').write_text('ab\n' if tag else 'a\n')
            front.save(atlas / f'src_{stem}.png')
            (front if tag else Image.new('RGB', (16, 16), 'blue')).save(atlas / f'src1_{stem}.bmp')
        sources, layers = map_use.read_atlas(atlas)
        rows, _, _, _ = map_use.compare(atlas, 0, sources[0], layers[0])
        matches = rows[0][3]
        self.assertEqual(matches['90:1'][:2], ('0.0%', '0.0%'))
        self.assertEqual(matches['90:1_z64'][:2], ('100.0%', '100.0%'))

    def test_compare_two_originals_with_one_layer(self):
        atlas = self.directory
        (atlas / 'report.txt').write_text(
            'biome 0 layout -1 (test) depth 3 seed 8: signature plaza, coordinates 42\n')
        (atlas / 'lent.txt').write_text('lent 0 map 90:0: first\nlent 0 map 90:1: second\n')
        name = 'b00_l-1_d3_s8'
        (atlas / f'cells_{name}.txt').write_text(' 10 ab\n(x from 3)\n')
        image = Image.new('RGB', (16, 16), 'green')
        image.save(atlas / f'{name}.png')
        for i in range(2):
            stem = f'b00_90_{i}'
            (atlas / f'src_{stem}.txt').write_text('ab\n' if not i else 'a\n')
            image.save(atlas / f'src_{stem}.png')
            image.save(atlas / f'src1_{stem}.bmp')
        sources, layers = map_use.read_atlas(atlas)
        rows, shapes, used, checks = map_use.compare(atlas, 0, sources[0], layers[0])
        matches = rows[0][3]
        self.assertEqual(checks, {'90:0': (0, 0), '90:1': (0, 100)})
        self.assertEqual(matches['90:1'], ('100.0%', '0.0%', '0.0%', 0, 0))
        self.assertEqual(matches['Any'], ('100.0%', '100.0%', '100.0%', 2, 0))
        self.assertEqual(len(shapes['Any'].difference(used)), 1)

        Image.new('RGB', (16, 16), 'red').save(atlas / 'src_b00_90_1.png')
        Image.new('RGB', (16, 16), 'red').save(atlas / 'src1_b00_90_1.bmp')
        rows, _, _, _ = map_use.compare(atlas, 0, sources[0], layers[0])
        self.assertEqual(rows[0][3]['90:0'], ('100.0%', '100.0%', '100.0%', 2, 1))


if __name__ == '__main__':
    unittest.main()
