"""Pictures for the 0.29.0 notes from the cut's takes.

After python3 tools/trailer.py 0.29.0 --keep --footage, run
python3 tools/trailers/v0_29_0_pictures.py. The older takes and the
updater are whole frames from the project's pr-media history. Fetch
that branch first in a single-branch clone.
"""
import io
import os
from pathlib import Path
import subprocess
import sys
import tempfile

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import before_after
import build
import pil_nearest  # noqa: F401  (whole pixels on every Pillow build)

ROOT = Path(build.ROOT)
WORK = ROOT / '.build' / 'trailer-0.29.0'
SHOTS = ROOT / 'docs' / 'screenshots'
CLIPS = ROOT / 'docs' / 'clips'
MEDIA = 'ba0530304e4bbcc97f723ffdb56220af7c2a6f64:prs/t3/'


def recorded(path, frame=0):
    data = subprocess.check_output(['git', 'show', MEDIA + path], cwd=ROOT)
    with Image.open(io.BytesIO(data)) as im:
        im.seek(frame)
        assert im.width * 2 == im.height * 3 and im.width % 240 == 0
        return im.convert('RGB').resize((240, 160), Image.NEAREST)


def take(name, sample):
    with Image.open(WORK / name / f'{sample:04d}.png') as im:
        return im.convert('RGB')


def pictures():
    def pair(name, old, new, left='Before', right='0.29.0'):
        im = before_after.pair(old, new, left, right)
        im.save(SHOTS / f'{name}-29.png', optimize=True)

    def compare(name, folder, old, new):
        pair(name, recorded(f'{folder}/{old}.png'), recorded(f'{folder}/{new}.png'))

    pair('compare-home', recorded('lan-homepage/old-row.png'), take('hp-walk', 223))
    pair('meadow', take('hp-pad', 30), take('den-full', 149), 'The Den landing', 'The meadow')
    pair('partner', take('vp-folder', 20), take('den-power', 82), 'In your folder', 'In your row')
    pair('recording', take('den-song', 18), take('den-dance', 104), 'On the Net', 'At home')
    pair('archive', recorded('archive-batches/auto.gif', 1), take('hp-files', 276), 'Auto', 'At the desk')
    pair('recovery', recorded('partner-evolution/before-home.gif', 24), recorded('partner-evolution/both-home.gif', 24))
    compare('compare-square', 'net-square-festival', 'central-before', 'central-meet')
    compare('compare-seaside', 'seaside-tidal-plazas', 'old-map', 'new-map')
    pair('signals', take('signals', 41), take('signals', 215), 'Cut one signal', 'Find both relays')
    pair('compare-glitch', recorded('rethink-glitch-layer-visuals/before.gif', 103), take('fracture', 158))
    pair('compare-guardian', recorded('guardian-threshold/before.gif', 70), take('seal', 147))
    compare('compare-december', 'winter-city-snowfall', 'before', 'plaza')
    pair('compare-tv', recorded('add-megaman-intro-video/original.png'), take('living-room', 65))
    download = recorded('fix-updater-download-flow/download.png')
    pair('updater', download, recorded('fix-updater-download-flow/package.png'), 'Downloading', 'Ready to install')


def montage(name, cuts, poster):
    """The same beats as the trailer, a little more time per reveal."""
    with tempfile.TemporaryDirectory(dir=WORK) as tmp:
        png = Path(tmp) / 'png'
        png.mkdir()
        count = 0
        for scene, start, end, step in cuts:
            for sample in range(start, end, step):
                im = take(scene, sample)
                im.save(png / f'{count:05d}.png')
                if count == poster:
                    im.save(CLIPS / f'{name}.png', optimize=True)
                count += 1
        if build.encode_clip(name, tmp, str(CLIPS), count, (240, 160)):
            raise SystemExit(f'could not encode {name}')


def partner():
    """Follow one Mettaur from fetch to the V2 reveal and its counter hit."""
    for name, scene, frame in (('den', 'den-full', 149), ('vp', 'den-team', 48), ('grow', 'den-evolve', 214)):
        take(scene, frame).save(SHOTS / f'{name}-29.png', optimize=True)
    montage('den-partner-29', [('den-fetch', 0, 68, 1), ('den-evolve', 201, 377, 1),
                               ('den-power', 0, 145, 1)], 68 + (352 - 201))


def site():
    """Whole frames for the wiki and the longer takes for Inside the game."""
    partner()
    for name, path in (('gate', 'lan-homepage/gate'), ('archive-desk', 'lan-homepage/archive'),
                       ('weekly', 'net-square-festival/weekly'), ('parade', 'net-square-festival/central-meet')):
        recorded(path + '.png').save(SHOTS / f'{name}-29.png', optimize=True)
    for name, scene, frame in (
            ('boardwalk', 'boardwalk', 78), ('home', 'hp-walk', 48), ('garden', 'hp-walk', 223),
            ('threshold', 'seal', 97), ('heatman', 'seal', 147), ('crystal', 'unlock', 22),
            ('exit', 'unlock', 190), ('circuit', 'fracture', 112), ('tear', 'fracture', 38)):
        take(scene, frame).save(SHOTS / f'{name}-29.png', optimize=True)
    montage('glitch-29', [('fracture', 0, 248, 1)], 158)
    montage('square-29', [('promenade-lan', 10, 271, 1)], 96)
    montage('legends-29', [('bass-cloak', 28, 100, 1), ('duo-gold', 26, 100, 1),
                           ('grey-rise', 26, 114, 1)], 177)
    montage('gregar-29', [('beast-roar', 44, 153, 1), ('beast-fire', 8, 166, 1)], 20)


if __name__ == '__main__':
    os.environ.setdefault('CYBERWORLD_DOCKER_NAME', 'cw-home-notes')
    pictures()
    site()
    montage('den-evolutions-29', [('den-gunner', 286, 430, 2), ('den-swordy', 286, 430, 2),
                                  ('den-evolve', 238, 382, 2)], 199)
    montage('den-games-29', [('den-dig', 221, 263, 1), ('den-rally', 99, 141, 1),
                             ('den-manor', 86, 128, 1), ('den-castle', 179, 221, 1),
                             ('den-school', 167, 209, 1)], 28)
    montage('guardians-29', [('seal', 111, 157, 1), ('bass-cloak', 30, 76, 1),
                             ('duo-gold', 27, 73, 1), ('grey-rise', 30, 76, 1),
                             ('beast-roar', 47, 93, 1)], 165)
