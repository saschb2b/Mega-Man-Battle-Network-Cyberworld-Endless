#!/usr/bin/env python3
"""Check BN4's shared recipes against the player's cartridges.

python3 tools/bn4_blue.py CARTRIDGE.gba [RED.gba]
The normal loader verifies and prepares Blue Moon or a Japanese cartridge.
Red Sun (USA) is the oracle only here. Nothing from either game is written
out. See docs/rom/bn4.md and docs/rom/japan.md.
"""
import argparse
import os
from pathlib import Path
import re
import struct
from zlib import crc32

from rom_pair import load_pair

ROOT = Path(__file__).resolve().parents[1]
BUS = 0x08000000
SIZE = 8 << 20
# Where an edition's bracket blocks lie, by the name src/emu/xbracket.c's own_blocks
# gives each. Only these have checksums of their own: the plate positions and ids and the
# lit lines (Blue Moon), the screen (Japan) and the art. Compare every other block byte
# for byte.
BRACKET = {'BUS + BN4_BRACKET_DATA': 0x043814, 'BUS + BN4_PLATE_DATA': 0x103F90, 'BUS + BN4_PLATE_LINES': 0x4B7E50,
           'BN4_BRACKET_TILES': 0x6C4E40}


def check(ok, where):
    if not ok:
        raise SystemExit('BN4 check failed: ' + where)


def load(cartridge, red):
    with cartridge.open('rb') as f:
        code = f.read(0xB0)[0xAC:]
    check(code in (b'B4BE', b'B4WJ', b'B4BJ'), f'{cartridge.name} is no other edition of BN4 ({code})')
    return code, *load_pair(red, cartridge, code, 'xrom_blue_moon', check, told=code[2:3] == b'B')


def own_blocks(code):
    """The checksums the engine expects of edition `code`'s own bracket blocks."""
    text = (ROOT / 'src/emu/xbracket.c').read_text()
    rows = re.findall(r'\{ "' + code.decode() + r'", ([^,]+), 0x([0-9A-F]{8})u \}', text)
    check(rows, 'no bracket rows for ' + code.decode())
    return {BRACKET[where]: int(crc, 16) for where, crc in rows}


def blocks(red, blue, own):
    count = 0
    special = set()
    for path in (ROOT / 'src/emu').glob('*bn4*.c'):
        text = re.sub(r'static const XvBlock bn6copy_blocks\[\] = \{.*?\};', '', path.read_text(), flags=re.S)
        for start, end, crc in re.findall(r'\{ 0x08([0-9A-F]{6}), 0x08([0-9A-F]{6}), [^,]*, 0x([0-9A-F]{8})u', text):
            a, b = int(start, 16), int(end, 16)
            where = f'{path.name} at {start}'
            check(crc32(red[a:b]) == int(crc, 16), 'Red Sun recipe ' + where)
            if a in own and path.name == 'xbracket_bn4.c':
                check(crc32(blue[a:b]) == own[a], 'own bracket ' + where)
                special.add(a)
            else:
                check(red[a:b] == blue[a:b], 'recipe ' + where)
            count += 1
    check(count >= 656 and special == own.keys(), 'incomplete recipe coverage')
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


def tables(red, blue, code):
    moon, japan = code[2:3] == b'B', code[3:4] == b'J'
    text = () if japan else ((0x747FF8, 0x74B180 - 0x747FF8), (0x74CBE0, 0x750200 - 0x74CBE0))
    for start, size in ((0x003A24, 95 * 4), (0x003C40, 165 * 4), (0x003F78, 130 * 4), (0x00E108, 4),
                        (0x011888, 253 * 12), (0x0F5F50, 253 * 40), *text):
        check(red[start:start + size] == blue[start:start + size], f'table at {start:06X}')
    drums = 0x153CD4 + (20 if moon else 0)
    check(red[0x153CD4:0x153CD8] == blue[drums:drums + 4], 'drum kit key zero')
    for chip in range(389):
        at = 0x0197EC + 44 * chip
        row = bytearray(blue[at:at + 32])
        if moon and 221 <= chip <= 256:
            row[0x16] ^= 1  # opposite-edition flag, cleared by xrec_from_bn4
        if japan:
            row[0x18:0x1A] = red[at + 0x18:at + 0x1A]  # its place in the kana's order
        check(red[at:at + 32] == row, f'chip {chip}')
        for field, size in ((32, 128), (36, 1536), (40, 32)):
            a, b = (pointer(d, at + field) for d in (red, blue))
            check(b == (a - 1292 if moon and a >= 0 else a), f'chip {chip} art pointer {field}')
            # (BugCharg's picture has words on it. No run gives the chip: xreg_bn4.py, OUT_OF)
            if a >= 0 and not (japan and chip == 310 and field == 36):
                check(red[a:a + size] == blue[b:b + size], f'chip {chip} art at field {field}')
    records = list(encounters(red))
    check(len(records) == 4663 and records == list(encounters(blue)), 'net encounter entities')
    print(f'{len(records)} encounter entries, 253 enemy and reward rows, 389 chips and the common tables agree')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('cartridge', type=Path)
    folder = Path(os.environ.get('CYBERWORLD_ROM_DIR', '~/.cache/mmbn-ref/roms')).expanduser()
    parser.add_argument('red', type=Path, nargs='?', default=folder / 'bn4rs.gba')
    args = parser.parse_args()
    code, red, blue = load(args.cartridge, args.red)
    blocks(red, blue, own_blocks(code))
    tables(red, blue, code)


if __name__ == '__main__':
    main()
