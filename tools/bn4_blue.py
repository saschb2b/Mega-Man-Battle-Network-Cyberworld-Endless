#!/usr/bin/env python3
"""Check BN4's shared recipes against the player's two US cartridges.

python3 tools/bn4_blue.py BLUE.gba [RED.gba]
The normal loader verifies and prepares Blue Moon. Red Sun is the oracle
only here. Nothing from either game is written out. See docs/rom/bn4.md.
"""
import argparse
import ctypes
import os
from pathlib import Path
import re
import struct
import subprocess
import tempfile
from zlib import crc32

ROOT = Path(__file__).resolve().parents[1]
BUS = 0x08000000
SIZE = 8 << 20
# Only the plate positions and ids, lit lines and tournament graphics
# have their own checksums. Compare every other block byte for byte.
BRACKET = {0x103F90: 0xBEB1AB75, 0x4B7E50: 0x75EA1EAA, 0x6C4E40: 0xC822D2D0}
LOADER = '''
#include "rom.h"
#include <stdlib.h>

const void *load(const char *path) {
    return xrom_load(path) ? XR[XROM_BN4_RED_SUN_US].data : NULL;
}

void unload(void) {
    XRom *slot = &XR[XROM_BN4_RED_SUN_US];
    free(slot->data);
    *slot = (XRom){0};
}
'''


def check(ok, where):
    if not ok:
        raise SystemExit('BN4 check failed: ' + where)


def load(blue, red):
    with tempfile.TemporaryDirectory() as work:
        lib = Path(work) / 'loader.so'
        includes = ['-I' + str(d) for d in (ROOT / 'src').iterdir() if d.is_dir()]
        subprocess.run(['cc', '-shared', '-fPIC', '-std=c11', '-D_DEFAULT_SOURCE', '-O2', *includes,
                        'src/core/rom.c', 'src/core/rom_file.c', 'src/core/inflate.c', 'src/core/rom_blue.c', 'src/core/rom_ds.c', 'src/core/rom_ds_music.c',
                        'src/emu/thumb_reloc.c', '-x', 'c', '-', '-o', lib], cwd=ROOT, input=LOADER, text=True, check=True)
        loader = ctypes.CDLL(str(lib))
        loader.load.argtypes = [ctypes.c_char_p]
        loader.load.restype = ctypes.c_void_p
        loader.xrom_blue_moon.restype = ctypes.c_bool
        loader.unload.restype = None
        bad = Path(work) / 'bad.gba'
        with bad.open('wb') as f:
            f.seek(0xAC)
            f.write(b'B4BE')
            f.truncate(SIZE)
        check(not loader.load(os.fsencode(bad)), 'bad checksum accepted')
        views = []
        for first, second, moon in ((blue, red, True), (red, blue, False)):
            addr = loader.load(os.fsencode(first))
            check(addr and loader.xrom_blue_moon() == moon, f'loading {first.name}')
            check(not loader.load(os.fsencode(second)), 'two editions in one slot')
            check(loader.xrom_blue_moon() == moon, 'second edition replaced the first')
            views.append(ctypes.string_at(addr, SIZE))
            loader.unload()
        check(views[1] == red.read_bytes(), 'Red Sun changed')
        return views[1], views[0]


def blocks(red, blue):
    count = 0
    special = set()
    for path in (ROOT / 'src/emu').glob('*bn4*.c'):
        text = re.sub(r'static const XvBlock bn6copy_blocks\[\] = \{.*?\};', '', path.read_text(), flags=re.S)
        for start, end, crc in re.findall(r'\{ 0x08([0-9A-F]{6}), 0x08([0-9A-F]{6}), [^,]*, 0x([0-9A-F]{8})u', text):
            a, b = int(start, 16), int(end, 16)
            where = f'{path.name} at {start}'
            check(crc32(red[a:b]) == int(crc, 16), 'Red Sun recipe ' + where)
            if a in BRACKET and path.name == 'xbracket_bn4.c':
                check(crc32(blue[a:b]) == BRACKET[a], 'Blue Moon bracket ' + where)
                special.add(a)
            else:
                check(red[a:b] == blue[a:b], 'Blue Moon recipe ' + where)
            count += 1
    check(count >= 656 and special == BRACKET.keys(), 'incomplete recipe coverage')
    print(f'{count} recipe blocks checked, {len(special)} with edition-specific CRCs')


def pointer(data, at):
    return struct.unpack_from('<I', data, at)[0] - BUS


def encounters(data):
    # BN4_BATTLE_TABLES, as visitor_families.c walks them. Also check
    # groups without maps, which a run skips.
    groups = pointer(data, 0x017FB8 + 4)
    for group in range(21):
        maps = pointer(data, groups + 4 * group)
        if maps < 0:
            continue
        for slot in range(64):
            r = pointer(data, maps + 4 * slot)
            if not 0 <= r < SIZE:
                break
            for index in range(64):
                if r + 12 > SIZE or data[r] == 255:
                    break
                e = pointer(data, r + 8)
                if 0 <= e <= SIZE - 32:
                    end = e
                    while end < e + 32 and data[end] != 255:
                        end += 4
                    yield group, slot, index, data[e:end]
                r += 12


def tables(red, blue):
    for start, size in ((0x003A24, 95 * 4), (0x003C40, 165 * 4), (0x003F78, 130 * 4), (0x00E108, 4),
                        (0x011888, 253 * 12), (0x0F5F50, 253 * 40), (0x747FF8, 0x74B180 - 0x747FF8),
                        (0x74CBE0, 0x750200 - 0x74CBE0)):
        check(red[start:start + size] == blue[start:start + size], f'table at {start:06X}')
    check(red[0x153CD4:0x153CD8] == blue[0x153CE8:0x153CEC], 'drum kit key zero')
    for chip in range(389):
        at = 0x0197EC + 44 * chip
        row = bytearray(blue[at:at + 32])
        if 221 <= chip <= 256:
            row[0x16] ^= 1  # opposite-edition flag, cleared by xrec_from_bn4
        check(red[at:at + 32] == row, f'chip {chip}')
        for field, size in ((32, 128), (36, 1536), (40, 32)):
            a, b = (pointer(d, at + field) for d in (red, blue))
            check(b == (a - 1292 if a >= 0 else a), f'chip {chip} art pointer {field}')
            if a >= 0:
                check(red[a:a + size] == blue[b:b + size], f'chip {chip} art at field {field}')
    records = list(encounters(red))
    check(len(records) == 4663 and records == list(encounters(blue)), 'net encounter entities')
    print(f'{len(records)} encounter entries, 253 enemy and reward rows, 389 chips and the common tables agree')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('blue', type=Path)
    folder = Path(os.environ.get('CYBERWORLD_ROM_DIR', '~/.cache/mmbn-ref/roms')).expanduser()
    parser.add_argument('red', type=Path, nargs='?', default=folder / 'bn4rs.gba')
    args = parser.parse_args()
    red, blue = load(args.blue, args.red)
    blocks(red, blue)
    tables(red, blue)


if __name__ == '__main__':
    main()
