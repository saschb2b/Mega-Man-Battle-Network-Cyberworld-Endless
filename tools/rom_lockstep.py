#!/usr/bin/env python3
"""BN6's Japanese cartridge as it was sold beside its layout at the USA build's addresses, one script of buttons for both (docs/rom/japan.md).

  python3 tools/rom_lockstep.py bn6g_j.gba              # the original against the layout: the same pictures, play and memory
  python3 tools/rom_lockstep.py bn6g_j.gba bn6g_u.gba   # and the USA build against it: a battle against each enemy plays the same
  ... --only NAME...    # these runs alone: play, screens, talks, fights0 to fights5, usa0 to usa5
  ... --detail N        # up to N differing words of memory told at each mark

Needs Docker and romlab's image (docs/devtools/romlab.md). Everything is written under .build/lockstep/: the layout, the pictures
that differ (NAME/differs*.ppm) and each run's log. Exits 1 where a difference has no reason in EXPLAINED."""
import argparse
from array import array
from concurrent.futures import ThreadPoolExecutor
import hashlib
import os
from pathlib import Path
import re
import subprocess
import sys

import rom_jp

ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT / '.build/lockstep'
IMAGE = 'cyberworld-romlab:latest'
USA = '89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6'
OBJECTS = 0x032314 + 4 * 0x21, 0x032314 + 4 * 0x7D
FOE_HP = 0x0203AAAC    # the first enemy's

# Every enemy the game has: 29 virus families of six, 22 Navis of five versions, BassXX and MegaMan. The table's other rows have no name
# (families 0x1E and 0x1F, Navis 0x11 and 0x16, a sixth version), no record (from 0xEB) or a Mettaur's under another name.
NAVIS = [0x101 + 6 * n + v for n in range(24) if n + 1 not in (0x11, 0x16) for v in range(5)]
ENEMIES = [*range(1, 0xAF), *NAVIS, 0x172, 0x191]

# Memory that is not compared, and why.
APART = ['skip 020033F0 02003738', 'skip 020037D0 02003F78',    # the shops' stock: the layout has the USA build's rows
         'skip 02001C6C 02001C70', 'skip 020067C0 020067C4',    # the save's checksum, over that stock
         'skip 02011800 0203A800',    # what each mode unpacks: the layout keeps it where the USA build does, and the pictures show it
         # the L talk (4,199 bytes at most), apart from what else is unpacked there: a page of the PET covers it on the cartridge, which reads it again
         'skip 0203E000 0203EAD0', 'skip 0203EAD0 0203F068 beside',    # ... its end is a battle's while one runs
         'moved ' + ' '.join(f'{d & 0xFFFFFFFF:X}' for d in    # pointers into what a mode unpacks
                             (0x400, 0x600, 0xA00, 0x8800, 0x9600, 0x7A90, -0x100, -0x200, -0x400, -0x600, -0x2000, -0x4A00, -0x9C00))]

# Battles that differ from the cartridge's own, and why. Each plays as on the USA build, which its run beside that build shows.
BX = "BX reads past tables of four versions into the addresses behind them: read as numbers they are the USA build's here"
FALZAR = "where a part of him stands is reckoned from a buffer's address, which is the USA build's here"
START = "the cores stand some cycles apart as a battle is called on a map, and it clears what the cartridge's map left 0x600 higher"
EXPLAINED = {**dict.fromkeys(('10B', '13B', '14D', '159', '15F', '16B'), BX), **dict.fromkeys(('179', '17A', '17B', '17C', '17D'), FALZAR), 'start': START}

# From power-on to a map of the net with nothing told and nobody asking: the title, a new game, the opening's cutscene and chat
# dropped as src/emu/boot.c drops them, a warp to Central Area 1.
QUIET = ['set32 02011C6C 0', 'set32 02011C90 0', 'clr32 02009F38 C8', 'set8 02009CD0 0', 'set8 02009CD4 0']
BOOT = ['run 400', 'tap START 4', 'run 92', 'tap A 4', 'run 192', *QUIET, 'warp 90 0', 'run 120', *QUIET, 'run 60', 'mark boot']


def fights(part, never=''):
    """A sixth of the enemies, each from the same moment: START and A through the Custom screen, then random presses, MegaMan's HP held."""
    out = [*BOOT, 'keep', 'god 1000']
    for e in ENEMIES[part::6]:
        out += ['back', f'fight {e:X}', 'run 200', 'tap START', 'tap A', f'rnd {e} 1500 {never}', f'mark {e:03X}']
    return out


def screens():
    """The PET and its pages, opened and walked."""
    out = [*BOOT, 'tap START 4', 'run 60', 'mark pet']
    for page in range(8):
        out += [*['tap DOWN 4'] * page, 'tap A 4', 'run 90', *['tap DOWN 4', 'run 10'] * 3, 'tap A 4', 'run 60', f'rnd {page + 1} 300', f'mark page{page}',
                *['tap B 4', 'run 40'] * 4, 'tap START 4', 'run 60', 'tap START 4', 'run 60']
    return out


# the groups of maps: the real world's places, the comps, the net's areas
PLACES = [*range(7), 0x80, 0x81, 0x82, 0x83, 0x85, 0x88, 0x8C, 0x8D, *range(0x90, 0x97)]


def talks():
    """L on a map of each group, as it is entered, after the PET and after a battle won: a map's backdrop, a page and a battle each
    unpack what they need into the memory the talk is kept in."""
    listen = ['tap L 4', 'run 100', 'mash A 240', 'mash B 60', 'run 60']
    pet = ['tap START 4', 'run 60', 'tap A 4', 'run 90', *['tap B 4', 'run 40'] * 3]
    battle = ['fight 1', 'run 8', 'mark start', 'run 192', 'tap START', 'tap A', 'run 60', f'set16 {FOE_HP:08X} 1', 'mash B 900', 'mash A 700', *QUIET, 'run 120']
    out = [*BOOT, 'keep', 'god 1000']
    for group in PLACES:
        out += ['back', f'warp {group:X} 0', 'run 120', *QUIET, 'run 60', *listen, f'mark talk{group:02X}',
                *pet, *listen, f'mark pet{group:02X}', *battle, *listen, f'mark won{group:02X}']
    return out


# the game as a player would find it: the title, a new game, the opening, then an hour of anybody's buttons
PLAY = ['run 600', 'tap START 4', 'run 120', 'tap A 4', 'run 200', 'mash A 9000', 'mark opening', 'rnd 1 20000', 'mark roaming', 'rnd 2 40000', 'mark hours']
RUNS = {'play': PLAY, 'screens': screens(), 'talks': talks(), **{f'fights{i}': fights(i) for i in range(6)}}


def run(cmd, **more):
    p = subprocess.run(cmd, capture_output=True, text=True, **more)
    if p.returncode:
        sys.exit(f'rom_lockstep: {" ".join(map(str, cmd[:6]))}...: {p.stderr[-600:]}{p.stdout[-600:]}')
    return p.stdout


def docker(name, *cmd, script=None):
    return run(['docker', 'run', '--rm', '-i', '--network', 'none', '--name', f'cw-lockstep-{name}', '-u', f'{os.getuid()}',
                '-v', f'{ROOT}:/src:ro', '-v', f'{WORK}:/work', '-w', '/src', IMAGE, 'nice', '-n', '10', *cmd], input=script)


def lay_out(rom):
    """The cartridge, its layout and the map between them, in .build/lockstep/."""
    cart, t = rom_jp.tables(rom)
    if t.name != 'bn6':
        sys.exit(f'{rom}: BN6 is the one that runs; tools/bn4_blue.py compares BN4')
    view, cart = rom_jp.engine_view(cart, t.name), bytearray(cart)
    for n in OBJECTS:    # the two map objects freed on purpose: the reference stands without them too
        cart[t.cart_of(n):t.cart_of(n) + 4] = (rom_jp.BUS | t.cart_of(rom_jp.u32(view, n) & 0x7FFFFF)).to_bytes(4, 'little')
    (WORK / 'cartridge.gba').write_bytes(cart)
    (WORK / 'layout.gba').write_bytes(view)
    to = array('I', [rom_jp.NONE]) * (rom_jp.SIZE // 2)
    for c, v, n in t.parts[:t.mapped]:
        for i in range(c + 1 & ~1, c + n - 1, 2):
            to[i // 2] = v + i - c
    (WORK / 'map.bin').write_bytes(to.tobytes())


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('rom')
    a.add_argument('usa', nargs='?')
    a.add_argument('--only', nargs='+', default=[])
    a.add_argument('--detail', type=int, default=0)
    a.add_argument('--jobs', type=int, default=4)
    o = a.parse_args()
    WORK.mkdir(parents=True, exist_ok=True)
    lay_out(o.rom)
    runs = {n: ([*APART, *s], 'cartridge.gba', '/work/map.bin') for n, s in RUNS.items()}
    if o.usa:
        usa = Path(o.usa).read_bytes()
        if hashlib.sha1(usa).hexdigest() != USA:
            sys.exit(f'{o.usa}: not Gregar (USA)')
        (WORK / 'usa.gba').write_bytes(usa)
        # without L and R: each opens a text on the Custom screen, and one in another language ends at another frame
        runs |= {f'usa{i}': (fights(i, 'L R'), 'usa.gba', '-') for i in range(6)}
    if o.only:
        runs = {n: runs[n] for n in o.only}
    docker('build', 'sh', '-c', 'gcc -O2 -Wall -o /work/lockstep tools/romlab/lockstep.c -lmgba')

    def one(name):
        script, other, where = runs[name]
        (WORK / name).mkdir(exist_ok=True)
        for old in (WORK / name).glob('*.ppm'):
            old.unlink()
        text = '\n'.join(line + (f'\nram {o.detail}' if o.detail and line.startswith('mark') else '') for line in script) + '\n'
        log = docker(name, '/work/lockstep', f'/work/{other}', '/work/layout.gba', where, f'/work/{name}', script=text)
        (WORK / f'{name}.log').write_text(log)
        return name, log
    bad = seen = 0
    with ThreadPoolExecutor(o.jobs) as pool:
        for name, log in pool.map(one, runs):
            for m in re.finditer(r'mark (\S+) frames (\d+) pictures (\d+) first (\d+) pixels (\d+) parted (\d+) memory (\d+)', log):
                what, (frames, pictures, first, pixels, parted, memory) = m[1], map(int, m.groups()[1:])
                seen += 1
                # beside the USA build only the play counts: the letters on the screen are others, and so is the text in memory
                if not (parted if name.startswith('usa') else pictures or parted or memory):
                    continue
                why = None if name.startswith('usa') else EXPLAINED.get(what)
                bad += not why
                print(f'{name} {what}: {pictures} of {frames} pictures differ (the first {first}, up to {pixels} pixels), play parts at {parted}, '
                      f'{memory} words of memory: {why or "NOT EXPLAINED"}')
    print(f'{seen} marks in {len(runs)} runs, {bad} not explained')
    return bool(bad)


if __name__ == '__main__':
    sys.exit(main())
