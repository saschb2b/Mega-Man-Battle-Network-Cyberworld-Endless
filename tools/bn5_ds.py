#!/usr/bin/env python3
"""Check the engine adapter and direct data reuse between US Double Team DS and US Team Colonel.

Usage: python3 tools/bn5_ds.py DOUBLE.nds [COLONEL.gba]
Read only. Requires a C compiler and both cartridges. docs/rom/bn5-ds.md.
"""
import argparse
import hashlib
import os
from pathlib import Path
import re
import struct
from zlib import crc32

from rom_pair import load_ds

ROOT = Path(__file__).resolve().parents[1]
EMU = ROOT / 'src/emu'
DS = '251ac54ed93e680a64b2fc51f2b806d6b768acfc'
COLONEL = '5f472f78d8de2df01d5039e045c043cb40969a39'
BUS = 0x08000000
# BN5's XRomLayout (src/core/rom.c), group 0x90's 15 maps.
MAPS, COORDS = 0x0331CC, 0x033FC4
STAGES = (2, 2, 3, 3, 5)
RECIPES = ('xvirus_bn5', 'xnavi_bn5', 'xchips_bn5', 'soulcode_bn5')


def constants(header, prefix):
    text = (EMU / header).read_text()
    return {k: int(v, 0) for k, v in re.findall(
        rf'^#define {prefix}(\w+)\s+(0x[0-9A-Fa-f]+|[0-9]+)u?\b', text, re.M)}


def checked(path, size, sha1):
    if path.stat().st_size != size:
        raise SystemExit(f'{path.name}: expected {size} bytes')
    data = path.read_bytes()
    if hashlib.sha1(data).hexdigest() != sha1:
        raise SystemExit(f'{path.name}: wrong SHA-1 for this US edition')
    return data


def word(data, off):
    return struct.unpack_from('<I', data, off)[0]


def catalog(ds, h):
    """Walk the verified image's filenames. Keep ranges, never extract files."""
    fnt, fat = word(ds, h['FNT']), word(ds, h['FAT'])
    files = {}

    def visit(directory, prefix):
        nth = directory - h['ROOT']
        offset, index = struct.unpack_from('<IH', ds, fnt + nth * h['RECORD_SIZE'])
        pos = fnt + offset
        while ds[pos]:
            length = ds[pos]
            pos += 1
            end = pos + (length & 127)
            name = prefix + ds[pos:end].decode('ascii')
            pos = end
            if length & 128:
                visit(struct.unpack_from('<H', ds, pos)[0], name + '/')
                pos += 2
            else:
                files[name] = struct.unpack_from('<II', ds, fat + index * h['RECORD_SIZE'])
                index += 1

    visit(h['ROOT'], '')
    return files


def check(ok, where):
    if not ok:
        raise SystemExit('BN5 check failed: ' + where)


def maps(gba, ds, files):
    desc = word(gba, MAPS + 16 * 4) - BUS
    coords = word(gba, COORDS + 16 * 4) - BUS
    matches, slot = 0, 0
    for stage, count in enumerate(STAGES, start=90):
        for number in range(count):
            name = f'{stage}{number:02}'
            tiles = '9400' if stage == 94 else '9000'
            palette = ('9400', '9401', '9401', '9403', '9403')[number] if stage == 94 else f'{stage}00'
            parts = (tiles + '.pib', palette + '.clb', name + '.srb', name + '.scb')
            pointers = (*struct.unpack_from('<III', gba, desc + 12 * slot), word(gba, coords + 4 * slot))
            for part, ptr in zip(parts, pointers):
                a, b = files['data/rom/a/st' + part]
                start = ptr - BUS
                if ds[a:b] == gba[start:start + b - a]:
                    matches += 1
                else:
                    print(f'Mismatch in map {slot}, {part}')
            slot += 1
    check(matches == 4 * slot == 60, 'net map reads')
    print(f'Net maps: {matches}/{4 * slot} complete component reads across {slot} maps (shared files counted per map)')


def chips(gba, ds, files, header):
    h = constants('bn5.h', 'BN5_')
    fields = constants('bn6_chips.h', 'BN6_CHIP_')
    first = h['CHIP_RECORDS'] + fields['ICON_PTR']
    stride = fields['RECORD_SIZE']
    p = word(ds, header['ARM9'])
    regions = ((p, p + word(ds, header['ARM9_SIZE'])), files['data/rom/c/card_pix.bin'], files['data/rom/c/card_clt.bin'])
    for k, (label, size) in enumerate((('Icons', 128), ('Pictures', 0x540), ('Palettes', 32))):
        refs = {}
        for chip in range(h['CHIPS']):
            ptr = word(gba, first + stride * chip + k * 4) - BUS
            if 0 <= ptr <= len(gba) - size:
                refs.setdefault(ptr, []).append(chip)
        lo, hi = regions[k]
        other, missing = 0, []
        for ptr, ids in refs.items():
            data = gba[ptr:ptr + size]
            if ds.find(data, lo, hi) < 0:
                if data in ds:
                    other += 1
                else:
                    missing.append(ids)
        print(f'{label}: {len(refs) - len(missing)}/{len(refs)} distinct source ranges found, {other} outside the selected bank')
        for ids in missing:
            print('  No raw match for chip IDs', *ids)


def recipes(gba, ds, view):
    seen = set()
    for name in (*RECIPES, 'xnavi_darkmega'):
        source = (EMU / (name + '.c')).read_text()
        # The HeatMan control is from Gregar.
        source = re.sub(r'static const XvBlock heatman_blocks\[\] = \{.*?\};', '', source, flags=re.S)
        blocks = re.findall(r'\{ 0x08([0-9A-F]{6}), 0x08([0-9A-F]{6}), [^,]*, 0x([0-9A-F]{8})u', source)
        if not blocks:
            raise SystemExit(f'No recipe ranges read for {name}')
        for start, end, crc in blocks:
            lo, hi = int(start, 16), int(end, 16)
            if crc32(gba[lo:hi]) != int(crc, 16):
                raise SystemExit(f'Wrong Team Colonel CRC in {name} at {start}')
            check(view[lo:hi] == gba[lo:hi], f'{name} at {start}')
            seen.add((lo, hi))
        if name == RECIPES[-1]:
            direct = set(seen)
    sizes = [hi - lo for lo, hi in sorted(direct) if gba[lo:hi] in ds]
    print(f'Battle recipes: {len(sizes)}/{len(direct)} distinct ranges have an exact raw match. Match lengths:', *sizes)

    check(len(direct) >= 447 and len(seen) >= 454, 'incomplete battle coverage')
    for header in ('bn5.h', 'bn5_chips.h'):
        fields = constants(header, 'BN5_')
        for k in (field[:-4] for field in fields if field.endswith('_CRC')):
            lo = fields[k] - BUS
            hi = fields[k + '_END'] - BUS if k + '_END' in fields else lo + fields[k + '_SIZE']
            check(crc32(view[lo:hi]) == fields[k + '_CRC'] and view[lo:hi] == gba[lo:hi], k)
            seen.add((lo, hi))
    print(f'Installed source: {len(seen)} distinct CRC-checked ranges match, including DarkMegaMan and the chip helpers')


def prepared(gba, ds, view, files, header):
    h = constants('bn5.h', 'BN5_')
    fields = constants('bn6_chips.h', 'BN6_CHIP_')
    bank = files['data/rom/c/card_pix.bin'][0]
    check(bank == header['CARD_PIX'] and files['data/rom/ds/sound_data.sdat'][0] == header['SDAT'], 'DS banks')
    for i in range(h['CHIPS']):
        p = h['CHIP_RECORDS'] + fields['RECORD_SIZE'] * i
        check(view[p:p + 32] == gba[p:p + 32], f'chip {i} parameters')
        for k, size in enumerate((128, 0x540, 32)):
            at = p + fields['ICON_PTR'] + 4 * k
            addr = word(gba, at) - BUS
            if not 0 <= addr <= len(gba) - size:  # two live RAM palettes
                continue
            check(word(view, at) == BUS + addr, f'chip {i} art address {k}')
            expected = gba[addr:addr + size]
            if k == 1 and 315 <= i <= 317:
                rec = header['CHIPS'] + header['CHIP_SIZE'] * i
                start = bank + struct.unpack_from('<H', ds, rec + 36)[0] * 16
                expected = ds[start:start + size]
            check(view[addr:addr + size] == expected, f'chip {i} art {k}')
    print(f"Chip parameters and ROM art: {h['CHIPS']} records, including the DS picture at ids 315-317")
    for song in range(1, header['LAST_MUSIC'] + 1):
        row = header['SONGS'] + 8 * song
        addr = word(view, row) - BUS
        check(header['SONGS'] < addr < header['SEQ_END'] and 1 <= view[addr] <= 8, f'song {song}')
        for k in range(view[addr]):
            track = word(view, addr + 8 + k * 4) - BUS
            check(header['SONGS'] < track < addr, f'song {song}, track {k}')
    print(f"Music: {header['LAST_MUSIC']} MP2K headers with tracks inside their sequence region")


def portrait(src, dst, name):
    """Compare every visible object in all three sequences, including its palette, timing and tile bytes."""
    def objects(sprite, frame, index):
        tiles, pal, _, table = struct.unpack_from('<4I', sprite, frame)
        pos = table + word(sprite, table + index * 4)
        parts = []
        while sprite[pos:pos + 2] != b'\xff\xff':
            tile, x, y, size, shape = sprite[pos:pos + 5]
            count = ((1, 4, 16, 64), (2, 4, 8, 32), (2, 4, 8, 32))[shape & 3][size & 3]
            check(tile + count <= word(sprite, tiles) // 32, name + ' tiles')
            start = tiles + 4 + 32 * tile
            parts.append((x, y, size, shape, sprite[start:start + count * 32]))
            pos += 5
        return sprite[pal + 4:pal + 36], parts

    src, dst = src[4:], dst[4:]
    sub = word(dst, 12)
    check(word(src, 0) == 12 and word(dst, 0) == 4 and word(dst, sub) == 12, name + ' animation tables')
    count = 0
    for i in range(3):
        frame = word(src, 4 * i)
        step = sub + word(dst, sub + 4 * i)
        while True:
            index, delay, flags = dst[step:step + 3]
            check((delay, flags) == (src[frame + 16], src[frame + 18]), name + ' timing')
            check(objects(src, frame, 0) == objects(dst, 4, index), name + ' frame')
            count += 1
            step += 3
            if flags & 0x80:
                check(dst[step:step + 3] == b'\xff' * 3, name + ' terminator')
                break
            frame += 20
    return count


def teams(gba, ds, view, files, h):
    # The original nine mission values are evidence only. Keep the run's HP rule separate.
    hp = h['LIB_NAVI_HP']
    row = struct.Struct('<10H')
    rows = dict((n, values) for n, *values in row.iter_unpack(ds[hp:hp + 12 * row.size]))
    ref = constants('bn5_liberation.h', 'BN5_LIB_')['NAVI_HP'] - BUS
    check(ds[hp + 6 * row.size:hp + 12 * row.size] == gba[ref:ref + 6 * row.size], 'Colonel HP rows')
    check(sorted(rows) == list(range(1, 13)), 'Liberation roster')
    for n in range(1, 7):
        check(rows[n] == rows[n + 6], f'Liberation HP pair {n}')
    bodies = word(view, h['VIEW_LISTS'] + 6 * 4) - BUS
    faces = word(view, h['VIEW_LISTS'] + 8 * 4) - BUS
    frames = 0
    for i in (60, 62, *range(64, 78)):
        folder = 'b' if 64 <= i <= 68 else 'k' if i in (70, 72, 73, 74) else 'a'
        if folder == 'b':
            name = f'data/rom/b/man{i + 0x50:x}.bin'
            lo, hi = files[name]
            dest = word(view, bodies + i * 4) - BUS
            check(view[dest:dest + hi - lo] == ds[lo:hi], name)
        name = f'data/rom/{folder}/face{i + 0x50:x}.bin'
        lo, hi = files[name]
        dest = word(view, faces + i * 4) - BUS
        frames += portrait(ds[lo:hi], view[dest:dest + hi - lo], name)
    print(f'Portraits: {frames} frames across 16 DS portraits, including blink and speech')
    for field, stride in (('FACES', 256), ('PALS', 32)):
        src, dest = h['SOUL_' + field], h['VIEW_' + field]
        check(ds[src:src + 12 * stride] == view[dest:dest + 12 * stride], field)
    print('Both teams: 108 original HP values, five field sprites and portraits, twelve Soul faces and palettes')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('nds', type=Path)
    folder = Path(os.environ.get('CYBERWORLD_ROM_DIR', '~/.cache/mmbn-ref/roms')).expanduser()
    parser.add_argument('gba', type=Path, nargs='?', default=folder / 'bn5c.gba')
    args = parser.parse_args()
    h = constants('bn5_ds.h', 'BN5_DS_')
    ds = checked(args.nds, h['SIZE'], DS)
    gba = checked(args.gba, 8 << 20, COLONEL)
    files = catalog(ds, h)
    p = h['CODE']
    print(f'{ds[p:p + 4].decode()}: {len(files)} named files, {word(ds, h["FAT_SIZE"]) // h["RECORD_SIZE"]} allocation entries')
    print('Exact Team Colonel image embedded:', gba in ds)
    lo, hi = files['data/rom/ds/sound_data.sdat']
    print(f'Audio: {hi - lo} bytes, SDAT signature:', ds[lo:lo + 4] == b'SDAT')
    maps(gba, ds, files)
    chips(gba, ds, files, h)
    view = load_ds(args.nds, args.gba, check)
    print('Engine loader: DS alone, GBA editions, duplicate and bad digest refused')
    maps(view, ds, files)
    recipes(gba, ds, view)
    prepared(gba, ds, view, files, h)
    teams(gba, ds, view, files, h)


if __name__ == '__main__':
    main()
