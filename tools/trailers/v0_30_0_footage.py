"""0.30.0's takes (tools/trailers/cinema_takes.py), each named for what it
shows. The story's scenes run by themselves from `--dev story=N`
(docs/devtools/dev-menu.md); where A is pressed sets how long a line stands.

What may not be seen is in docs/game/unknown-caller.md and
docs/game/both-of-them.md: before a take is lengthened or a new one made,
look at every frame that comes into the cut."""
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path[:0] = [p for p in (ROOT, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tests', 'scenarios')) if p not in sys.path]
import capsule  # noqa: E402
import dream_land  # noqa: E402
import duty_roll  # noqa: E402
import keynote  # noqa: E402
import layer_blackout  # noqa: E402
import layer_firestorm  # noqa: E402
import layer_spirits  # noqa: E402
import layer_train  # noqa: E402
import netcafe  # noqa: E402
import next_layer_in_the_dark as dark  # noqa: E402
import unknown_caller as unknown  # noqa: E402
import virus_partner_calls as viruses  # noqa: E402

OPENING = '--scene town --seed 2 --dev story=1'
NIGHT = '--scene town --seed 2 --run-depth 10 --dev story='


def paged(frames, every=100):
    """A story scene paged on by A for so many frames, as fast as its lines are read."""
    return [('do', 'wait 200')] + [('do', f'press A 4; wait {every - 10}')] * ((frames - 200) // every)


def walk(area, seed, first, frames):
    """An area walked by the autopilot, filmed from `first` on."""
    return dict(lit=True, start=f'CYBERWORLD_AUTOPILOT=1 layer --seed {seed} --net-biome {area} --dev quiet',
                steps=[('do', f'wait {first}')], film=f'wait {frames}')


def battle(area, foes, wait, frames, dev='quiet,god', depth=None, first=100):
    """A battle the autopilot fights against `foes`, filmed from `wait` frames into it on."""
    run = f' --run-depth {depth}' if depth else ''
    return dict(lit=True, start=f'CYBERWORLD_AUTOPILOT=1 --scene emu --net-biome {area}{run} --seed 4 --dev {dev}',
                steps=[('do', f'wait {first}; foes {foes}; wait {wait}')], film=f'wait {frames}')


# (three of BN5's viruses; the custom screen's Beast button, a chip, and OK)
BEAST_OUT = ('wait 150; mash A 600; wait 30; foes 254@52/20C@41/260@63; wait 260; ' + 'press RIGHT; ' * 5
             + 'press DOWN; wait 10; press A; wait 90; press START; wait 20; press A')
# (the scenario's steps up to where Lan speaks to Mayl: WALK[6] as he does it the second time)
CALLED = max(i for i, s in enumerate(netcafe.MANY['call-roll']['STEPS']) if s == netcafe.WALK[6])
TAKES = {
    # ---- the story ----
    'night': dict(start=OPENING, film='wait 492; press A; wait 74; press A; wait 98; press A; wait 398; press A; wait 420'),
    'dark': dict(start=OPENING, steps=paged(4700), film='wait 260; ' + 'press A 4; wait 90; ' * 9),
    'morning': dict(start=OPENING, steps=paged(7800), film='wait 420; press A 4; wait 90; press A 4; wait 110; press A 4; wait 100'),
    'window': dict(start=NIGHT + '16', film='wait 372; press A 4; wait 176; press A 4; wait 130; press A 4; wait 230; press A 4; wait 420; press A 4; wait 200'),
    'stranger': dict(start=NIGHT + '11', film='wait 200; ' + 'press A 4; wait 80; ' * 6),
    'jack-in': dict(lit=True, start='room', film='place -40 -8 7; wait 10; press R; wait 470'),
    'deep': dict(lit=True, start='room --run-depth 16', steps=[('do', 'place -40 -8 7; wait 10; press R; wait 280')], film='wait 200'),
    'unknown': dict(lit=True, start=unknown.on_layer(2, unknown.TYPED), steps=[
        ('until', 'chat=open', 900), unknown.paged('chat=closed', 40), ('restart', unknown.on_layer(3, unknown.TYPED)),
        ('until', 'chat=open', 900), ('until', 'echoface=voice', 200)] + [('do', 'press A; wait 60')] * 4, film='press A; wait 150; press A; wait 100'),
    'light': dict(lit=True, start=dark.TOLD, steps=dark.ARRIVE + [('do', 'by exit'), ('repeat', 'wait 1', 'leaving!=no', 30)], film='wait 70'),
    # ---- the Net, wide ----
    'net': walk('x0', 8, 370, 260),                       # (what the film begins with: down a path to a warp, and out)
    'endless': dict(lit=True, start='--scene emu --seed 4 --run-depth 1 --net-biome x0 --dev quiet', steps=[('do', 'wait 250')],
                    film='wait 170'),                      # "Whoa... So this is the Endless Net." (the box opens some ten frames in)
    'galaxy': walk('x22', 5, 640, 260),
    'nebula': walk('x3', 6, 430, 280),
    # ---- the friends ----
    'call': dict(lit=True, start=netcafe.MANY['call-roll']['START'], steps=[s for s in netcafe.MANY['call-roll']['STEPS'][:CALLED]] + [
        ('do', 'place 130 102 7; wait 12')], film='press A; wait 60; ' + 'press A; wait 130; ' * 14),     # Dad and Mayl by the bus, Roll last
    'cafe': dict(lit=True, start=netcafe.HOME, steps=netcafe.ENTER,
                 film='hold UP+RIGHT 90; hold RIGHT 60; hold DOWN+RIGHT 60; hold UP+RIGHT 100'),
    'counter': dict(lit=True, start=netcafe.HOME, steps=netcafe.ENTER + [('do', 'place -36 -8 7; wait 60')], film='wait 396'),   # (beside the maker's note)
    'roll': dict(lit=True, start=duty_roll.dive(1), steps=duty_roll.MEET + duty_roll.ring(), film='wait 300'),
    'gutsman': dict(lit=True, start=netcafe.rescue(4, 7) + ',friends=6', steps=netcafe.FOUND,
                    film='wait 10; by patrol; wait 40; ' + 'press A; wait 80; ' * 5),
    'hammer': dict(lit=True, start=netcafe.rescue(4, 7, 'hp=100/100') + ',friends=6', steps=netcafe.FOUND + netcafe.ALARM + [
        netcafe.pick(1), ('do', 'wait 480; press START; wait 10; press A')], film='wait 340'),
    # ---- battles ----
    'burner': battle('x15', '3B8@52', 600, 340),
    'giga': battle('x15', '3B8@52', 420, 120, 'quiet,god,folder=320'),         # (GigaCan1, the answer to it)
    'meteor': battle('0', '03@52/03@41/03@63', 460, 60, 'quiet,god,folder=674', depth=4, first=460),
    'volcano': battle('x1', '2F0@42/2F6@53/2FC@63', 780, 100),
    'beast': dict(lit=True, start='--scene emu --run-depth 4 --seed 4 --net-biome x1 --dev quiet,god,powers', steps=[('do', BEAST_OUT)], film='wait 200'),
    # ---- the rest ----
    'train': dict(lit=True, start=layer_train.START, steps=layer_train.TO_THE_PAD + layer_train.TAKEN + layer_train.HIS_WORDS + [
        ('do', 'hold ASKED 500')], film='hold ASKED 200'),
    'fire': dict(lit=True, start=layer_firestorm.robots(), steps=layer_firestorm.ARRIVE + [('do', 'by lee1')] + layer_firestorm.SAID, film='wait 150'),
    'lamp': dict(lit=True, hud=True, start=layer_blackout.sky(depth=5), steps=layer_blackout.DARK, film='wait 40; by battery1; hold AHEAD 40; wait 60'),
    'spirits': dict(lit=True, hud=True, start=layer_spirits.haunt(), steps=layer_spirits.ARRIVE + layer_spirits.SEEN + [
        ('do', 'by strike1; wait 30; press A'), ('until', 'aim=knife', 200)], film='wait 10; press DOWN; wait 10; press A; wait 80'),
    'starfish': dict(lit=True, start=viruses.START, steps=viruses.called(852, f'{viruses.SNIPER}@52')[:-1],      # (from the press that calls it)
                     film='press A; wait 20; press A; wait 140'),
    'cartridges': dict(roms='empty', start='HOME={dir} --scene launcher', steps=[('do', 'wait 20')],
                       film='wait 10; drop {jp}/bn6.gba; wait 100'),        # (the game finds the other two beside it)
    'capsule': dict(lit=True, hud=True, start=capsule.LAYER, files=capsule.left_on('0 13'), steps=[('do', capsule.ARRIVE + '; wait 200')],
                    film='wait 10; press CAPSULE; wait 60; press A; wait 80'),
    'keynote': dict(start=keynote.LAYER, steps=[
        ('do', 'wait 150; mash A 300; wait 20'), ('repeat', 'mash A 60; wait 30', 'chat=closed'), ('until', 'screen=map', 600),
        ('do', 'keynote start')], film='wait 480; mash A 300'),
    'dream': dict(start=dream_land.FIRST_RUN, steps=[('do', 'wait 206')], film='wait 110'),
}


def japanese(work):
    """The Japanese releases, from the folder CYBERWORLD_ROM_DIR_JP names, as
    links called what the scenarios call them (a dropped path takes no space)."""
    there = os.environ.get('CYBERWORLD_ROM_DIR_JP', '')
    links = os.path.join(work, 'jp')
    os.makedirs(links, exist_ok=True)
    for name in sorted(os.listdir(there)) if there else ():
        path = os.path.join(there, name)
        with open(path, 'rb') as f:
            code = f.read(0xB0)[0xAC:0xAF]
        link = os.path.join(links, 'bn5.nds' if name.endswith('.nds') else 'bn6.gba' if code == b'BR5' else 'bn4.gba')
        if os.path.lexists(link):
            os.remove(link)
        os.symlink(path, link)
    if len(os.listdir(links)) != 3:
        raise SystemExit('CYBERWORLD_ROM_DIR_JP: a folder of the three Japanese releases (docs/multirom/overview.md)')
    return links


def takes(work):
    jp = japanese(work)
    return {n: {**t, 'film': t['film'].replace('{jp}', jp)} for n, t in TAKES.items()}
