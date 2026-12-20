#!/usr/bin/env python3
"""The PET catalogue, exported examples and comparison contract, without ROMs."""
from copy import deepcopy
from dataclasses import replace
import json
from pathlib import Path
import re
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import ui_atlas  # noqa: E402
import ui_capture  # noqa: E402
import ui_design  # noqa: E402
import ui_stories  # noqa: E402


class Atlas(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.stories = ui_stories.stories()
        cls.data = ui_design.design(cls.stories)

    def test_from_source(self):
        symbols = self.data['symbols']
        self.assertEqual(symbols['look_screen']['file'], 'src/gfx/pet_look.c')
        self.assertIn('src/director/reward_pick_draw.c', symbols['look_screen']['uses'])
        roles = self.data['tokens']
        self.assertIn('LOOK_BAND', roles['colors'])
        self.assertIn('LOOK_RAIL', roles['spacing'])
        self.assertIn('LOOK_FADE_IN', roles['motion'])
        self.assertNotIn('LOOK_FADE_IN', roles['spacing'])
        example = '#define LOOK_TEST rgba(13, 144, 255, 255) /* note */'
        self.assertEqual(ui_design.tokens(example)['colors']['LOOK_TEST'], '#0d90ff')
        with self.assertRaisesRegex(ValueError, 'unknown PET token'):
            ui_design.tokens('#define LOOK_UNKNOWN not_a_colour')

    def test_uncatalogued_helper(self):
        pages = deepcopy(self.data['pages'])
        for page in pages:
            page['symbols'] = [s for s in page['symbols'] if s != 'look_screen']
        with self.assertRaisesRegex(ValueError, 'uncatalogued PET helpers: .*look_screen'):
            ui_design.references(pages)

    def test_bad_recipes(self):
        pages = deepcopy(self.data['pages'])
        with self.assertRaisesRegex(ValueError, 'duplicate story'):
            ui_design.validate(pages, self.stories * 2)
        with self.assertRaisesRegex(ValueError, 'missing from design system'):
            ui_design.validate(pages, self.stories + [replace(self.stories[0], key='orphan')])
        with self.assertRaisesRegex(ValueError, 'invalid id or sample range'):
            ui_design.validate(pages, [replace(self.stories[0], frames=0), *self.stories[1:]])
        with self.assertRaisesRegex(ValueError, 'never kept'):
            ui_design.validate(pages, [replace(self.stories[0], steps=[('same', 'hp')]), *self.stories[1:]])
        pages[0]['stories'].append('missing')
        with self.assertRaisesRegex(ValueError, 'unknown stories'):
            ui_design.validate(pages, self.stories)

    def test_comparison_requires_a_real_region_and_role(self):
        def overrun(part):
            next(iter(part['variants'].values()))[2] = 500

        for message, change in (
                ('highlight outside', overrun),
                ('labelled public example', lambda p: next(iter(p['variants'].values()))[4].pop()),
                ('another part', lambda p: p.update(compare=[p['id']])),
                ('unknown token role', lambda p: p['roles'].append('LOOK_UNKNOWN')),
                ('helper outside', lambda p: p['symbols'].append('look_unknown'))):
            with self.subTest(message=message):
                parts = deepcopy(self.data['parts'])
                change(parts[0])
                with self.assertRaisesRegex(ValueError, message):
                    ui_design.check_parts(self.data['pages'], parts, self.data['tokens'])

    def test_composition_links(self):
        parts = deepcopy(self.data['parts'])
        parent, child = [p for p in parts if p['group'] == 'Components'][:2]
        parent['contains'] = [child['id']]
        child['contains'] = [parent['id']]
        with self.assertRaisesRegex(ValueError, 'cyclic component nesting'):
            ui_design.check_parts(self.data['pages'], parts, self.data['tokens'])
        frames = ui_design.public_frames(self.data['pages'])
        self.assertTrue(frames['second-library']['paired'])
        self.assertNotIn('second-library', {story for p in parts for story in p['stories']})

    def test_missing_translation(self):
        raw = (ui_design.DOCS / 'lists.md').read_text(encoding='utf-8')
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'lists.md'
            path.write_text(raw.replace('"Accessibility":', '"missing":'), encoding='utf-8')
            with self.assertRaisesRegex(ValueError, 'missing Japanese Accessibility'):
                ui_design.concept(path)

    def test_select(self):
        pick = lambda *args: {s.key for s in ui_design.select(self.data, self.stories, args)}
        self.assertEqual(pick('chip-pad'), {'chip-pad'})
        self.assertTrue({'chip-pad', 'chip', 'program'} <= pick('rewards'))
        self.assertTrue(pick('rewards') <= pick('control_tag'))
        self.assertIn('display', pick('look_screen'))
        self.assertTrue({'chip', 'chip-pad'} <= pick('key-face'))
        self.assertTrue(pick('key-face') <= pick('control_key'))
        with self.assertRaisesRegex(ValueError, 'no story'):
            pick('imaginary')

    def test_bundle(self):
        data = dict(self.data, stories={'route': {}}, build='</script><script>1</script>')
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            ui_atlas.write(out, data)
            self.assertIn('odsf_version: "0.2"', (out / 'index.md').read_text(encoding='utf-8'))
            self.assertIn('examples: ["index.html#routes"]', (out / 'routes.md').read_text(encoding='utf-8'))
            self.assertNotIn('examples:', (out / 'access.md').read_text(encoding='utf-8'))
            part = out / 'parts/key-face.md'
            self.assertIn('../index.html#key-face', part.read_text(encoding='utf-8'))
            self.assertNotIn('examples:', (out / 'parts/field-notice.md').read_text(encoding='utf-8'))
            ui_design.export(out, self.data)
            self.assertIn('../index.html#components/key-face', part.read_text(encoding='utf-8'))
            palette = (out / 'palette.md').read_text(encoding='utf-8')
            self.assertEqual(json.loads(re.search('^tokens: (.+)$', palette, re.M)[1]), data['tokens'])
            html = (out / 'index.html').read_text(encoding='utf-8')
            self.assertNotIn(data['build'], html)
            self.assertEqual(json.loads(re.search('id="catalog">(.+?)</script>', html)[1])['build'], data['build'])

    def test_launcher_uses_an_isolated_home_and_the_whole_window(self):
        story = next(s for s in self.stories if s.key == 'launcher')
        with tempfile.TemporaryDirectory() as root:
            (Path(root) / '.build').mkdir()
            with patch.object(ui_capture.cw, 'ROOT', root), patch.object(ui_capture.play, 'stop'), \
                    patch.object(ui_capture.cw, 'begin', side_effect=RuntimeError('before launch')) as begin:
                for display, size in [(None, '240x160'), ([61], '720x480')]:
                    with self.assertRaisesRegex(RuntimeError, 'before launch'):
                        ui_capture.play_story(story, 'test', display)
                    home, spec = begin.call_args.args
                    _, args, env, _ = ui_capture.cw.parse_start(spec)
                    self.assertEqual(env['HOME'], home)
                    self.assertEqual(args[args.index('--size') + 1], size)
                    self.assertFalse(Path(home).exists())

    def test_pixel_and_timing_changes(self):
        s = self.stories[0]
        with patch.object(ui_capture, 'encoded', side_effect=str), patch.object(ui_capture, 'play_story') as run:
            class Frame(str):
                size = (240, 160)
            run.side_effect = [([12], [Frame(f)], d) for f, d in [('A', 1), ('A', 1), ('B', 3), ('C', 3)]]
            with patch.object(ui_capture.pics, 'difference', return_value=(8, None)):
                sample = ui_capture.capture(s, 'current', 'base')
            self.assertEqual(sample['views']['native']['before'], [None])
            self.assertEqual(sample['views']['display']['differences'], [8])
            self.assertTrue(ui_atlas.changed(sample))
            sample['views']['display']['differences'] = [0]
            self.assertFalse(ui_atlas.changed(sample))
            sample['times'] = [13]
            self.assertTrue(ui_atlas.changed(sample))


if __name__ == '__main__':
    unittest.main()
