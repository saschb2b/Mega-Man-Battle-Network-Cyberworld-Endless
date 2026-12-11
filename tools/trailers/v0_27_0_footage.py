"""0.27.0's trailer footage: scripted headless runs (tools/trailer.py's
capture()) plus custom stereo 3D, second-screen, Simple-HUD Real-Op, and
zipped-ROM captures in footage(keep).

Every scene runs on BN6's ROM alone (BN6_ONLY). A sample is every second
game frame from `first`: sample = (frame - first) // 2.
"""
import os
import shutil
import sys
import threading
import zipfile

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT)
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import build  # noqa: E402
import trailer as kit  # noqa: E402

AUTO = {'CYBERWORLD_AUTOPILOT': '1'}
WEAK = {'CYBERWORLD_AUTOPILOT': 'weak'}


def frames(script):
    return sum(int(step.split(':')[0]) for step in script.split(',') if step)


def cmd(commands):
    steps = []
    for c in commands.split(';'):
        w = c.split()
        if not w:
            continue
        if w[0] == 'press':
            steps += [f'{w[2] if len(w) > 2 else 6}:{w[1]}', '6:']
        elif w[0] == 'hold':
            steps.append(f'{w[2]}:{w[1]}')
        elif w[0] == 'wait':
            steps.append(f'{w[1]}:')
        elif w[0] == 'mash':
            steps += [f'4:{w[1]}', '6:'] * max(1, int(w[2]) // 10)
        else:
            steps.append('0:' + ' '.join(w))
    assert len(steps) <= 512, len(steps)
    return ','.join(steps)


def net(seed, depth, dev, biome=None):
    b = ['--net-biome', str(biome)] if biome is not None else []
    return ['--scene', 'emu', '--run-depth', str(depth), '--seed', str(seed), *b, '--dev', dev]


ARRIVE = '150:,' + '6:A,4:,' * 30 + '20:,'

# Backdrops (Dad's hello & thanks)
WALK_SKY = ARRIVE + '120:DOWN+RIGHT,120:UP+RIGHT,120:DOWN+LEFT,120:'
WALK_AREA = ARRIVE + '90:DOWN+RIGHT,90:UP+RIGHT,90:'

# Segment 2: Isometric cyberworld minimap (SELECT toggled open; packets & energy path animate live)
MAP_OPEN = ARRIVE + '6:SELECT,160:'

# Segment 3: Title lift & Run Summary two-tab switch
TITLE_LIFT = '70:,6:START,120:'
SUMMARY_TABS = '90:,6:R,120:,6:L,90:'

# Segment 4: Real Operation (SciLab Link Relay, autonomous combat + stances + cartridges, Options HUD, Synchro, Lab)
RELAY_MEET = ARRIVE + '0:by relay,30:,20:AHEAD,12:,6:A,160:,6:A,140:'
REALOP_FIGHT = cmd(
    'wait 150; mash A 300; wait 30; wait 300; '
    'press DOWN; wait 90; press A; wait 110; '
    'press UP; wait 100; press RIGHT; wait 70; press A; wait 120; '
    'press B; wait 120; press RIGHT; wait 60; press B; wait 120; press A; wait 140'
)
REALOP_OPTS = cmd(
    'wait 40; press SELECT; wait 120; press R; wait 20; press R; wait 20; '
    + 'press DOWN; wait 8; ' * 4 + 'wait 50; press RIGHT; wait 80'
)
REALOP_SYNCHRO = cmd(
    'wait 150; mash A 300; wait 30; wait 420; press A; wait 80; press A; wait 120; '
    'mash A 240; wait 120; press DOWN; wait 40; press DOWN; wait 40'
)
REALOP_LAB = cmd(
    'wait 520; mash A 300; wait 240; place -34 -36 7; wait 10; '
    + 'press A; wait 45; ' * 6 + 'press LEFT; wait 15; press A; wait 45; '
    'press R; wait 20; press R; wait 20; '
    + 'press DOWN; wait 10; ' * 3 + 'wait 50; press RIGHT; wait 90'
)

# Recap scenes
LIB_DEEP = cmd(
    'wait 40; mash A 460; wait 30; press START; wait 40; '
    'press DOWN; wait 6; press DOWN; wait 6; press A; wait 60; '
    + 'press DOWN; wait 4; ' * 110 + 'wait 80'
)

SCENES = {
    'dive-walk': (net(1, 4, 'quiet', 2), WEAK, WALK_SKY, frames(ARRIVE) + 10, frames(WALK_SKY)),
    'area-a': (net(1, 1, 'quiet', 0), WEAK, WALK_AREA, frames(ARRIVE) + 10, frames(WALK_AREA)),
    'area-b': (net(2, 4, 'quiet', 1), WEAK, WALK_AREA, frames(ARRIVE) + 10, frames(WALK_AREA)),
    'area-c': (net(3, 4, 'quiet', 3), WEAK, WALK_AREA, frames(ARRIVE) + 10, frames(WALK_AREA)),
    'onward': (net(2, 4, 'quiet', 2), WEAK, WALK_SKY, frames(ARRIVE) + 10, frames(WALK_SKY)),
    'n3ds-fast': (net(3, 4, 'quiet', 3), WEAK, WALK_SKY, frames(ARRIVE) + 10, frames(WALK_SKY)),
    'map-sky': (net(1, 4, 'quiet,mapall', 2), {}, MAP_OPEN, frames(ARRIVE) + 14, frames(MAP_OPEN)),
    'map-green': (net(3, 4, 'quiet,mapall', 3), {}, MAP_OPEN, frames(ARRIVE) + 14, frames(MAP_OPEN)),
    'map-nest': (net(3, 10, 'quiet,mapall', 7), {}, MAP_OPEN, frames(ARRIVE) + 14, frames(MAP_OPEN)),
    'title-lift': (['--scene', 'title'], {}, TITLE_LIFT, 20, frames(TITLE_LIFT)),
    'summary-tabs': (['--scene', 'summary', '--run-depth', '4'], {}, SUMMARY_TABS, 20, frames(SUMMARY_TABS)),
    'relay-meet': (net(4, 4, 'relay,quiet'), {}, RELAY_MEET, frames(ARRIVE) + 10, frames(RELAY_MEET)),
    'realop-fight': (net(4, 4, 'relay,relayyes,quiet,god,folder=301/15'), {}, REALOP_FIGHT, 760, frames(REALOP_FIGHT)),
    'realop-opts': (['--scene', 'title', '--dev', 'settings'], {}, REALOP_OPTS, frames(REALOP_OPTS) - 140, frames(REALOP_OPTS)),
    'realop-synchro': (net(4, 4, 'relay,relayyes,quiet,onehit,god'), {}, REALOP_SYNCHRO, frames(REALOP_SYNCHRO) - 180, frames(REALOP_SYNCHRO)),
    'recap-recomp': (['--scene', 'title'], {'RECOMPLAUNCHER': '1'}, '100:', 40, 100),
    'recap-lib': (['--scene', 'town', '--seed', '2', '--dev', 'library=1'], {}, LIB_DEEP, frames(LIB_DEEP) - 70, frames(LIB_DEEP)),
    'recap-copybot': (net(104912, 2, 'quiet', 15), {}, ARRIVE + '0:by exitside,80:', frames(ARRIVE) + 10, frames(ARRIVE) + 80),
}

BN6_ONLY = tuple(SCENES.keys())


def _capture_stereo_seq(work, name, args, script, frame_list, keep):
    """Capture a sequence of CYBERWORLD_STEREO_SHOT frames (480x160 L|R)
    and emit 240x160 frames alternating L/R smoothly (3D stereo wiggle
    displaying the perspective-tilted 6x3 battlefield cleanly in 2D video)."""
    out = os.path.join(work, name)
    if keep and os.path.isdir(out) and len(os.listdir(out)) >= 48:
        return
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    rel = os.path.relpath(work, ROOT)
    bn6 = build.docs_rom_mounts()
    raw = os.path.join(work, 'stereo-raw-' + name)
    shutil.rmtree(raw, ignore_errors=True)
    os.makedirs(raw)

    gate = threading.Semaphore(6)
    errs = []

    def grab(idx, fr):
        with gate:
            ddir = os.path.join(raw, f'd{idx}')
            os.makedirs(ddir, exist_ok=True)
            bmp = f'/src/{rel}/stereo-raw-{name}/s{idx:03d}.bmp'
            code = build.docker(
                'build/host/cyberworld', '--headless', '--rom-dir', '/rom',
                '--data-dir', f'/src/{rel}/stereo-raw-{name}/d{idx}',
                *args, '--input', script, '--frames', str(fr + 2),
                mounts=bn6, env=[('CYBERWORLD_STEREO_SHOT', f'{fr}:{bmp}')])
            if code:
                errs.append((idx, code))

    threads = [threading.Thread(target=grab, args=(i, f)) for i, f in enumerate(frame_list)]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    if errs:
        sys.exit(f'stereo capture {name} failed: {errs}')

    # Each stereo BMP is L|R side-by-side (960x320 at 2x or 480x160 at 1x).
    # Split cleanly at w // 2, scale each eye to 240x160 nearest, and smoothly
    # oscillate Left/Right every 6 video frames so the 3D perspective & parallax pop.
    build.keep_pil_nearest()
    ims = []
    for i in range(len(frame_list)):
        im = Image.open(os.path.join(raw, f's{i:03d}.bmp')).convert('RGB')
        w, h = im.size
        left = im.crop((0, 0, w // 2, h)).resize((240, 160), Image.NEAREST)
        right = im.crop((w // 2, 0, w, h)).resize((240, 160), Image.NEAREST)
        ims.append((left, right))
    total = 60
    for n in range(total):
        idx = min(len(ims) - 1, int(n * len(ims) / total))
        eye = 1 if (n // 6) % 2 else 0
        ims[idx][eye].save(os.path.join(out, f'{n:04d}.png'))
    shutil.rmtree(raw, ignore_errors=True)
    print('captured stereo', name)


def footage(keep):
    """Extra scenes that need CYBERWORLD_STEREO_SHOT, second-screen output,
    pre-configured Simple HUD settings, or a zipped ROM."""
    work = kit.WORK
    rel = os.path.relpath(work, ROOT)
    bn6 = build.docs_rom_mounts()

    # 1. Perspective 3D battle (active combat with Mettaurs)
    inp_b = '150:,' + '4:A,6:,' * 30 + '20:,0:foes 01@42/01@63,300:,6:START,10:,6:A,260:'
    _capture_stereo_seq(work, 'stereo-battle', net(1, 1, 'quiet,god', 0), inp_b,
                        list(range(920, 1020, 5)), keep)

    # 2. Continuous 3D behind Battle Custom chip-select screen
    inp_c = '150:,' + '4:A,6:,' * 30 + '20:,0:foes 01@42/01@63,280:,6:RIGHT,30:,6:RIGHT,30:,6:A,40:'
    _capture_stereo_seq(work, 'stereo-custom', net(1, 1, 'quiet,god', 0), inp_c,
                        list(range(730, 830, 10)), keep)

    # 3. Clean sky depth & upright enemies in Central Area battle
    inp_q = '150:,' + '4:A,6:,' * 30 + '20:,0:foes 1B@52/01@61,300:,6:START,10:,6:A,260:'
    _capture_stereo_seq(work, 'stereo-quaker', net(1, 1, 'quiet,god', 0), inp_q,
                        list(range(920, 1020, 5)), keep)

    # 4. Second-screen live isometric cyberworld minimap (320x240 -> 240x160 centered)
    out = os.path.join(work, 'map-second')
    if not (keep and os.path.isdir(out) and len(os.listdir(out)) >= 48):
        shutil.rmtree(out, ignore_errors=True)
        os.makedirs(out)
        ddir = os.path.join(work, 'data-map-second')
        shutil.rmtree(ddir, ignore_errors=True)
        os.makedirs(ddir)
        first, last = 500, 620
        code = build.docker(
            'build/host/cyberworld', '--headless', '--rom-dir', '/rom',
            '--data-dir', f'/src/{rel}/data-map-second',
            *net(1, 4, 'quiet,mapall', 2), '--input', ARRIVE + '160:',
            '--frames', str(last + 1), '--second-shot-range', f'{first}:{last}:/src/{rel}/map-second/s',
            mounts=bn6)
        if code:
            sys.exit('capturing map-second failed')
        build.keep_pil_nearest()
        n = 0
        for f in range(first, last + 1):
            p = os.path.join(out, f's{f:05d}.bmp')
            if (f - first) % 2 == 0:
                im = Image.open(p).convert('RGB')
                # Fit 320x240 cleanly into 240x160 (aspect 4:3 -> 213x160 centered on dark navy)
                sc = im.resize((213, 160), Image.BILINEAR)
                canvas = Image.new('RGB', (240, 160), (8, 30, 66))
                canvas.paste(sc, ((240 - 213) // 2, 0))
                canvas.save(os.path.join(out, f'{n:04d}.png'))
                n += 1
            if os.path.exists(p):
                os.remove(p)
        print('captured map-second')

    # 5. Simple Real-Op HUD live combat (pre-saved realop_hud = simple in settings.ini)
    out = os.path.join(work, 'realop-simple-fight')
    if not (keep and os.path.isdir(out) and len(os.listdir(out)) >= 48):
        shutil.rmtree(out, ignore_errors=True)
        os.makedirs(out)
        ddir = os.path.join(work, 'data-realop-simple-fight')
        shutil.rmtree(ddir, ignore_errors=True)
        os.makedirs(ddir)
        with open(os.path.join(ddir, 'settings.ini'), 'w') as fh:
            fh.write('realop_hud = simple\n')
        first, last = 820, 1020
        code = build.docker(
            'build/host/cyberworld', '--headless', '--rom-dir', '/rom',
            '--data-dir', f'/src/{rel}/data-realop-simple-fight',
            *net(4, 4, 'relay,relayyes,quiet,god,settings,folder=301/15'),
            '--input', REALOP_FIGHT, '--frames', str(last + 1),
            '--shot-range', f'{first}:{last}:/src/{rel}/realop-simple-fight/f',
            mounts=bn6)
        if code:
            sys.exit('capturing realop-simple-fight failed')
        n = 0
        for f in range(first, last + 1):
            p = os.path.join(out, f'f{f:05d}.bmp')
            if (f - first) % 2 == 0:
                im = Image.open(p).convert('RGB')
                w, h = im.size
                im.crop(((w - 240) // 2, (h - 160) // 2, (w + 240) // 2, (h + 160) // 2)).save(os.path.join(out, f'{n:04d}.png'))
                n += 1
            if os.path.exists(p):
                os.remove(p)
        print('captured realop-simple-fight')

    # 6. Zipped ROM recap tile (ROMs screen showing BN6 loaded from a .zip)
    out = os.path.join(work, 'recap-zip')
    if not (keep and os.path.isdir(out) and len(os.listdir(out)) >= 1):
        shutil.rmtree(out, ignore_errors=True)
        os.makedirs(out)
        zdir = os.path.join(work, 'ziprom')
        shutil.rmtree(zdir, ignore_errors=True)
        os.makedirs(zdir)
        bn6_path = os.path.join(build.default_rom_dir(), 'bn6-gregar-us.gba')
        with zipfile.ZipFile(os.path.join(zdir, 'bn6-gregar-us.zip'), 'w', zipfile.ZIP_DEFLATED) as zf:
            zf.write(bn6_path, 'bn6-gregar-us.gba')
        ddir = os.path.join(work, 'data-recap-zip')
        shutil.rmtree(ddir, ignore_errors=True)
        os.makedirs(ddir)
        code = build.docker(
            'build/host/cyberworld', '--headless', '--rom-dir', '/rom',
            '--data-dir', f'/src/{rel}/data-recap-zip',
            '--scene', 'title', '--input', '60:,6:R,120:',
            '--frames', '181', '--shot-range', f'140:180:/src/{rel}/recap-zip/f',
            mounts=[(os.path.abspath(zdir), '/rom:ro')])
        if code:
            sys.exit('capturing recap-zip failed')
        n = 0
        for f in range(140, 181):
            p = os.path.join(out, f'f{f:05d}.bmp')
            if (f - 140) % 2 == 0:
                im = Image.open(p).convert('RGB')
                w, h = im.size
                im.crop(((w - 240) // 2, (h - 160) // 2, (w + 240) // 2, (h + 160) // 2)).save(os.path.join(out, f'{n:04d}.png'))
                n += 1
            if os.path.exists(p):
                os.remove(p)
        print('captured recap-zip')

    # 7. Battle Lab STAGE -> Real-Op: Off -> On (deterministic open via before_after.played)
    out = os.path.join(work, 'realop-lab')
    if not (keep and os.path.isdir(out) and len(os.listdir(out)) >= 48):
        import before_after as ba
        shutil.rmtree(out, ignore_errors=True)
        os.makedirs(out)
        base_steps = [
            ('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20),
            ('until', 'held=none', 600),
            ('do', 'place -34 -36 7; wait 10'),
            ('repeat', 'press A; wait 40', 'lab~builder', 30),
            ('do', 'wait 20; press R; wait 20; press R; wait 20; press DOWN; wait 10; press DOWN; wait 10; press DOWN; wait 20'),
        ]
        im_off = ba.played('build/host/cyberworld', 'lab-off', '--scene home --run-depth 7 --seed 3 --dev lab', base_steps, ())
        im_on = ba.played('build/host/cyberworld', 'lab-on', '--scene home --run-depth 7 --seed 3 --dev lab',
                          base_steps + [('do', 'press RIGHT; wait 30')], ())
        for n in range(60):
            (im_off if n < 18 else im_on).save(os.path.join(out, f'{n:04d}.png'))
        print('captured realop-lab')
