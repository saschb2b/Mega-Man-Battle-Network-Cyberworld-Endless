#!/usr/bin/env python3
"""Check the engine adapter and direct data reuse between US Double Team DS and US Team Colonel.
Given Rockman EXE 5 DS: Twin Leaders (Japan), check the view the engine prepares from that one.

Usage: python3 tools/bn5_ds.py DOUBLE.nds [COLONEL.gba]
Read only. Requires a C compiler and both cartridges. docs/rom/bn5-ds.md.
"""
import argparse
import hashlib
import math
import os
from pathlib import Path
import re
import struct
from zlib import crc32

from rom_pair import load_ds

ROOT = Path(__file__).resolve().parents[1]
EMU = ROOT / 'src/emu'
DS = '251ac54ed93e680a64b2fc51f2b806d6b768acfc'
TWIN_LEADERS = '91c0e8cbab2b1887e73f9f0275514965f51f29b8'
COLONEL = '5f472f78d8de2df01d5039e045c043cb40969a39'
BUS = 0x08000000
# BN5's XRomLayout (src/core/rom.c), group 0x90's 15 maps.
MAPS, COORDS = 0x0331CC, 0x033FC4
STAGES = (2, 2, 3, 3, 5)
RECIPES = ('xvirus_bn5', 'xnavi_bn5', 'xchips_bn5', 'soulcode_bn5')
# What the engine reads of the Liberation boards by a name of bn5_liberation.h, and how much of it: each piece whole,
# the digits no playthrough has shown among it. The view reads as zeros wherever no span reaches.
PIECES = dict(
    NAVI_HP=6 * 20, ITEM_KINDS=6 * 8, MISSION_ANIMS=9 * 4, BONUS_ICONS=5 * 4,
    HUD_MASKS=8 * 8 + 4, HUD_DIGITS=10 * 32, HUD_FRAME=11 * 32, HUD_PAL=32,
    HP_BOX=64, HP_BOX_DIGITS=10 * 64, HP_BOX_BLANK=64, DIGITS=10 * 64, DIGITS_PAL=32, HARM_PAL=32,
    LVIEW_ARROWS=16 * 32, LVIEW_CROSS=4 * 32, PHASE_ZERO=10 * 32, PHASE_WORDS_PAL=2 * 32,
    WINDOW_TILES=9 * 32, WINDOW_BG_PAL=32, CURSOR_TILES=4 * 32, CURSOR_PAL=32)
# ... and what is held apart: the missions (boards), the text (pieces), and the letters of lib_piece_cheer, which no
# board shows since its battles end on BN6's own banner. No view has those.
APART = {'MISSIONS', 'TEXT', 'LETTERS', 'LETTER_SPACE', 'LETTER_BANG', 'LETTER_CAPS', 'BIG_DIGITS', 'BANNER_PAL'}
# The sprites the boards draw by a name there, as their list and how many follow one another in it. An item's icon and
# the BonusPanel's are picked by the cartridge's own tables (sprites).
SPRITES = dict(OUTLINE=(7, 1), WARP_SPRITE=(7, 1), FLAME_SPRITE=(7, 1), BLOW_SPRITE=(7, 1), HEAL_SPRITE=(7, 1), GUARD_SPRITE=(6, 3))

# The real world's maps, a table a group (area_src.c), and the rooms of SciLab's that the engine takes pieces of.
ROOMS = 0x0331B4
LAB = (1, (0, 3, 4))
# The opening's cels in cel.c's order: the files of their tiles and colours, and of the map that lays them out.
CELS = dict(BOARD=('op300a', 'op300b'), BURSTS_IN=('op410a',) * 2, ARM_PAST=('op411a',) * 2, AIMS=('op412a',) * 2, FIRES=('op413a',) * 2)
# Dr. Hikari in the field, and the portraits with a mood in xpeople.c's order.
PEOPLE = ('man05', 'face05', 'face44', 'face43', 'face45', 'face34')


def constants(header, prefix):
    text = (EMU / header).read_text()
    return {k: int(v, 0) for k, v in re.findall(
        rf'^#define {prefix}(\w+)\s+(0x[0-9A-Fa-f]+|[0-9]+)u?\b', text, re.M)}


def checked(path, size, sha1):
    if path.stat().st_size != size:
        raise SystemExit(f'{path.name}: expected {size} bytes')
    data = path.read_bytes()
    if hashlib.sha1(data).hexdigest() != sha1:
        raise SystemExit(f'{path.name}: wrong SHA-1 for its edition')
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


def boards(gba, ds, view, h):
    """Follow both teams' pointers independently of the prepared span table."""
    lib = constants('bn5_liberation.h', 'BN5_LIB_')
    offset = 12 + 4 * lib['PTR_PANELS']
    delta = word(ds, h['ARM9']) - word(ds, h['ARM9_RAM'])
    pos = h['LIB_MISSIONS']
    panels = 0
    for i in range(lib['MISSION_COUNT']):
        rec = lib['MISSIONS'] - BUS + i * lib['MISSION_SIZE']
        start = word(gba, rec + offset) - BUS
        end = start
        while gba[end] != 255:
            end += 4
            panels += 1
        end += 1
        label = f'Liberation board {i + 1}'
        for _ in range(2 if i else 1):
            for k in (0, 6):
                check(ds[pos+k:pos+k+2] == gba[rec+k:rec+k+2] == view[rec+k:rec+k+2], label + ' map and origin')
            src = word(ds, pos + offset) + delta
            check(ds[src:src+end-start] == gba[start:end], label + ' DS panel list')
            pos += lib['MISSION_SIZE']
        check(word(view, rec + offset) == BUS + start and view[start:end] == gba[start:end], label + ' prepared panel list')
    print(f'Liberation boards: {lib["MISSION_COUNT"]} maps, {panels} panels and all list terminators')

    # lib_piece_gauge reads a digit tile and a mask at each possible count.
    # Compare every count, including those a playthrough might never show.
    digits = lib['HUD_DIGITS'] - BUS
    masks = lib['HUD_MASKS'] - BUS
    for key, start, size in (('HUD_DIGITS', digits, 10 * 32), ('HUD_MASKS', masks, 8 * lib['OP_MAX'] + 4)):
        source = h['LIB_' + key]
        check(ds[source:source+size] == gba[start:start+size], f'Liberation DS {key}')
    for op in range(lib['OP_MAX'] + 1):
        tile, mask = digits + 32 * op, masks + 8 * op
        check(view[tile:tile+32] == gba[tile:tile+32], f'Order Points digit {op}')
        check(word(view, mask) == word(gba, mask), f'Order Points mask {op}')
    print(f'Liberation gauge: digits and bar masks match for 0 through {lib["OP_MAX"]} Order Points')


def liberation():
    """The boards' names in the engine's headers, and those its code uses."""
    lib = {**constants('bn5_liberation.h', 'BN5_LIB_'), **constants('bn5_liberation_rules.h', 'BN5_LIB_')}
    code = ''.join(re.sub(r'/\*.*?\*/', '', p.read_text(), flags=re.S) for p in (ROOT / 'src').rglob('*.c'))
    return lib, {n for n in re.findall(r'\bBN5_LIB_(\w+)', code) if n in lib}


def pieces(gba, ds, view, files, h):
    """The boards' tables, digits, frames and words, in either cartridge's view."""
    lib, used = liberation()
    read = {n for n in used if lib[n] >= BUS}
    check(read <= PIECES.keys() | APART, 'Liberation pieces not listed here: ' + ' '.join(sorted(read - PIECES.keys() - APART)))
    wrong = [n for n, size in PIECES.items() if view[lib[n] - BUS:lib[n] - BUS + size] != gba[lib[n] - BUS:lib[n] - BUS + size]]
    check(not wrong, 'Liberation pieces missing in the view: ' + ' '.join(wrong))

    def file(name):
        return next(r for n, r in files.items() if n.endswith('/' + name))

    lo, hi = file('liberate.msg')
    check(archive(view, lib['TEXT'] - BUS) == archive(ds[lo:hi]), 'Liberation text')
    # The L view's words are the cartridge's own but for the way back: "L or R" there, our boards' L alone (rom_ds.c,
    # lview_keys), its key Team Colonel's from the second row on.
    lo, hi = file('libe_cockpit00.bin')
    at = h['VIEW_LVIEW']
    sprites = [s[4:] for s in (view[at:at + hi - lo], ds[lo:hi], gba[lib['LVIEW_SPRITE'] - BUS:])]
    phases = [objects(s, word(s, 0), lib['LVIEW_PHASES'], 'L view') for s in sprites[:2]]
    check(phases[0] == phases[1], 'L view phases')
    ours, own, colonel = (objects(s, word(s, 0), lib['LVIEW_KEYS'], 'L view') for s in sprites)
    key, there, reference = (parts.pop(h['LVIEW_BACK']) for _, parts in (ours, own, colonel))
    check(ours[0] == own[0] == colonel[0] and ours[1] == own[1][:-1], 'L view keys')
    check(key[:4] == there[:4] and key[4][32:] == there[4][32:] and key[4][4:32] == reference[4][4:32], 'L view way back')
    print(f'Liberation pieces: {len(PIECES)} whole, every one the engine names, the text and the L view\'s words')


def sprites(gba, ds, view, files, h):
    """The files of the sprites the boards draw, whole in either cartridge's view: Team Colonel's, the frames no
    playthrough has shown among them. (A file ends its last list of objects with five FF and fills up to a word. Two
    FF end it for whoever reads it, and the view may hold no more.)"""
    lib, used = liberation()
    named = {n for n in used if (n == 'OUTLINE' or n.endswith('_SPRITE')) and lib[n] < BUS}
    check(named == SPRITES.keys(), 'Liberation sprites not listed here: ' + ' '.join(sorted(named ^ SPRITES.keys())))
    kinds, slots = lib['ITEM_KINDS'] - BUS + lib['ICON_OF'], lib['BONUS_ICONS'] - BUS
    drawn = {(group, lib[n] + i) for n, (group, count) in SPRITES.items() for i in range(count)}
    drawn |= {(lib['SPRITE_LIST'], gba[kinds + 8 * k]) for k in range(lib['ITEM_KIND_COUNT'])}
    drawn |= {(lib['BONUS_ICON_LIST'], gba[slots + 4 * k]) for k in range(lib['BONUS_SLOTS'])}
    missing = []
    for group, index in sorted(drawn):
        at, ours = (word(data, word(data, h['VIEW_LISTS'] + 4 * group) - BUS + 4 * index) - BUS for data in (gba, view))
        whole = [ds[lo:hi] for lo, hi in files.values() if hi - lo > 64 and ds[lo:hi] == gba[at:at + hi - lo]]
        check(whole, f'Liberation sprite {group}:{index} in no file')
        size = whole[0].rindex(b'\xff' * 5) + 2
        if ours != at or view[at:at + size] != gba[at:at + size]:
            missing.append(f'{group}:{index}')
    check(not missing, 'Liberation sprites missing in the view: ' + ' '.join(missing))
    # The BonusPanel's words, the one packed sprite of theirs, are the cartridge's own but for the size their unpacked
    # form begins with (+5), which the US view has from Team Colonel.
    packed = word(view, word(view, h['VIEW_LISTS'] + 4 * lib['BONUS_ICON_LIST']) - BUS + 4 * lib['BONUS_WORDS'])
    lo, hi = next(r for n, r in files.items() if n.endswith('/libe_telop00_bin_lz.bin'))
    at = (packed & 0x7FFFFFFF) - BUS
    check(packed >> 31 and view[at:at + 5] == ds[lo:lo + 5] and view[at + 7:at + hi - lo] == ds[lo + 7:hi], 'BonusPanel words')
    print(f'Liberation sprites: {len(drawn)} whole, every one the boards draw, and the BonusPanel\'s words')


def story(gba, ds, view, files, h):
    """What Dr. Hikari's lab is made of (sci_lab.c), he and the moods of its people (xpeople.c), and the opening's five
    cels (cel.c), whole in either view."""
    at = ROOMS + 4 * LAB[0]
    check(word(view, at) == word(gba, at), 'SciLab room table')
    for room in LAB[1]:
        record = word(gba, at) - BUS + 12 * room
        for part, ptr in zip(('pib', 'clb', 'srb'), struct.unpack_from('<III', gba, record)):
            lo, hi = files[f'data/rom/a/st{LAB[0]:02}{room:02}.{part}']
            start = ptr - BUS
            check(ds[lo:hi] == gba[start:start + hi - lo] == view[start:start + hi - lo], f'SciLab room {room}, {part}')
        check(view[record:record + 12] == gba[record:record + 12], f'SciLab room {room}, its record')
    for i, (key, (name, drawn)) in enumerate(CELS.items()):
        small = h['CEL_SMALL'] + i * h['CEL_STEP']
        for file, start in ((name + '_ch', h['CEL_' + key]), (name + '_pl', small), (drawn + '_sc', small + h['CEL_MAP'])):
            lo, hi = files[f'data/rom/db/{file}.bin']
            check(view[start:start + hi - lo] == ds[lo:hi], f'cel {file}')
    for i, name in enumerate(PEOPLE):
        lo, hi = files[f'data/rom/a/{name}.bin']
        start = h['MOODS'] + (i - 1) * h['MOOD_STEP'] if i else h['HIKARI']
        check(view[start:start + hi - lo] == ds[lo:hi] and hi - lo <= (h['MOOD_STEP'] if i else h['HIKARI_SIZE']), name)
    print(f'The story: {len(LAB[1])} rooms of SciLab, {len(PEOPLE)} of its people\'s sprites and {len(CELS)} cels of the opening, whole')


def title(ds, view, files, h):
    """The title's picture, printed on the card the ROMs screen draws (launcher_label.c), whole in either view, and the
    header's checksum that tells any DS game (rom.c)."""
    for name, key in (('title.bin', 'TITLE'), ('title00.srn', 'TITLE_MAP'), ('title00.clt', 'TITLE_PAL')):
        lo, hi = next(files[f] for f in (f'data/rom_usa/a/{name}', f'data/rom/a/{name}') if f in files)
        check(view[h[key]:h[key] + hi - lo] == ds[lo:hi], f'title: {name}')
    check(struct.unpack_from('<H', ds, h['LOGO_SUM'])[0] == 0xCF56, "the header's logo checksum")
    print('The title: its tiles, map and colours, whole')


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

    check(len(direct) >= 460 and len(seen) >= 467, 'incomplete battle coverage')
    for header in ('bn5.h', 'bn5_chips.h'):
        fields = constants(header, 'BN5_')
        for k in (field[:-4] for field in fields if field.endswith('_CRC')):
            lo = fields[k] - BUS
            hi = fields[k + '_END'] - BUS if k + '_END' in fields else lo + fields[k + '_SIZE']
            check(crc32(view[lo:hi]) == fields[k + '_CRC'] and view[lo:hi] == gba[lo:hi], k)
            seen.add((lo, hi))
    print(f'Installed source: {len(seen)} distinct CRC-checked ranges match, including DarkMegaMan and the chip helpers')


def ds_card(ds, files, header, chip):
    """Read the three native card fields, independent of the GBA art and the adapter's links."""
    rec = header['CHIPS'] + header['CHIP_SIZE'] * chip
    icon, picture, palette = struct.unpack_from('<IHH', ds, rec + 32)
    return (word(ds, header['ARM9']) + icon - word(ds, header['ARM9_RAM']),
            files['data/rom/c/card_pix.bin'][0] + picture * 16,
            files['data/rom/c/card_clt.bin'][0] + palette * 16)


def prepared(gba, ds, view, files, header):
    h = constants('bn5.h', 'BN5_')
    fields = constants('bn6_chips.h', 'BN6_CHIP_')
    # Follow the same list and entry the installer copies into Gregar.
    table = word(view, header['VIEW_LISTS'] + 4 * 3) - BUS
    sprite = word(view, table + 4 * 0x49) - BUS
    src = header['OTENKO_SPRITE']
    size = 0x689
    check(0 <= sprite <= len(view) - size and view[sprite:sprite+size] == gba[sprite:sprite+size]
          == ds[src:src+size], 'Otenko sprite 3:49')
    bank = files['data/rom/c/card_pix.bin'][0]
    check(bank == header['CARD_PIX'] and files['data/rom/ds/sound_data.sdat'][0] == header['SDAT'], 'DS banks')
    for i in range(h['CHIPS']):
        p = h['CHIP_RECORDS'] + fields['RECORD_SIZE'] * i
        check(view[p:p + 32] == gba[p:p + 32], f'chip {i} parameters')
        # Both teams' cards. The GBA reference aliases the other team's
        # art and uses RAM for two palettes, so compare directly with A5TE.
        native = ds_card(ds, files, header, i) if 301 <= i <= 314 else None
        for k, size in enumerate((128, 0x540, 32)):
            at = p + fields['ICON_PTR'] + 4 * k
            addr = word(gba, at) - BUS
            if native:
                start, dest = native[k], word(view, at) - BUS
                check(0 <= start <= len(ds) - size and 0 <= dest <= len(view) - size
                      and view[dest:dest+size] == ds[start:start+size], f'DS chip {i} art {k}')
                continue
            check(0 <= addr <= len(gba) - size, f'unexpected RAM art for chip {i}')
            check(word(view, at) == BUS + addr, f'chip {i} art address {k}')
            expected = gba[addr:addr + size]
            if k == 1 and 315 <= i <= 317:
                rec = header['CHIPS'] + header['CHIP_SIZE'] * i
                start = bank + struct.unpack_from('<H', ds, rec + 36)[0] * 16
                expected = ds[start:start + size]
            check(view[addr:addr + size] == expected, f'chip {i} art {k}')
    print(f"Chip parameters and ROM art: {h['CHIPS']} records, including 42 DS art fields at ids 301-314 and the DS picture at ids 315-317")
    for song in range(1, header['LAST_MUSIC'] + 1):
        row = header['SONGS'] + 8 * song
        addr = word(view, row) - BUS
        check(header['SONGS'] < addr < header['SEQ_END'] and 1 <= view[addr] <= 8, f'song {song}')
        for k in range(view[addr]):
            track = word(view, addr + 8 + k * 4) - BUS
            check(header['SONGS'] < track < addr, f'song {song}, track {k}')
    print(f"Music: {header['LAST_MUSIC']} MP2K headers with tracks inside their sequence region")


def sounds(gba, ds, view, h):
    """Use SDAT's directory and Team Colonel's MP2K table as independent checks."""
    sdat = h['SDAT']
    info = sdat + word(ds, sdat + 24)
    fat = sdat + word(ds, sdat + 32)

    def half(at):
        return struct.unpack_from('<H', ds, at)[0]

    def entry(kind, number):
        table = info + word(ds, info + 8 + 4 * kind)
        check(number < word(ds, table), 'SDAT entry')
        return info + word(ds, table + 4 + 4 * number)

    def file(kind, number, field):
        index = word(ds, entry(kind, number))
        check(index == h[field], field)
        start, size = struct.unpack_from('<II', ds, fat + 12 + 16 * index)
        check(start + size <= h['SOUND_BYTES'], field + ' outside staged SDAT')
        return sdat + start

    seq = file(1, 0, 'SFX_ARCHIVE')
    bank = file(2, 0, 'SFX_BANK')
    waves = file(3, half(entry(2, 0) + 4), 'SFX_WAVES')
    check(ds[seq:seq + 4] == b'SSAR' and ds[bank:bank + 4] == b'SBNK' and ds[waves:waves + 4] == b'SWAR', 'effects files')
    kinds = ds[bank + 60:bank + 60 + 4 * word(ds, bank + 56):4]
    check([kinds.count(k) for k in (1, 2, 3)] == [80, 7, 1], 'sampled, pulse and noise programs')
    count = word(ds, waves + 56)
    check(count == 80 and all(ds[waves + word(ds, waves + 60 + i * 4)] == 2 for i in range(count)), 'IMA ADPCM waves')
    records = {i: seq + 32 + 12 * i for i in range(word(ds, seq + 28))}
    present = {i: row for i, row in records.items() if word(ds, row) != 0xffffffff}
    effects = {i: row for i, row in present.items() if not half(row + 4) and i not in (0, 100)}
    check(len(effects) == h['SFX_COUNT'] and max(effects) == h['SFX_LAST'], 'effects in bank 0')
    check(len(present) - len(effects) - 2 == 242, 'separate voice calls')
    for i in range(h['SFX_FIRST'], h['SFX_LAST'] + 1):
        addr = word(view, h['SONGS'] + 8 * i)
        if i not in effects:
            check(not addr, f'empty sound {i}')
            continue
        seq_pos = seq + word(ds, seq + 24) + word(ds, effects[i])
        tracks = 1
        if ds[seq_pos] == 0xfe:
            while ds[seq_pos + 3 + (tracks - 1) * 5] == 0x93:
                tracks += 1
        check(h['SONGS'] < addr - BUS < h['SEQ_END'] and view[addr - BUS] == tracks, f'effect {i} tracks')
    # Only the player assignment numbers come from the reference.
    table = constants('bn5_music.h', 'BN5_')['GUEST_SONGS'] - BUS
    text = (ROOT / 'src/audio/xsong.c').read_text()
    pairs = re.findall(r'\{ XROM_BN5_DS_US, (0x[0-9A-F]+), 0x[0-9A-F]+, (\d+) \}', text)
    assigned = {int(i, 0): int(player) for i, player in pairs if int(i, 0) >= h['SFX_FIRST']}
    check(len(assigned) == 37 and all(i in effects and gba[table + i * 8 + 4] == p for i, p in assigned.items()), 'effect players')
    print(f'Effects: {len(effects)} sequences, {count} samples, {len(assigned)} MP2K player assignments')
    # Seven cartridges, including both editions of BN3 and BN4. US
    # recognition excludes index 6 even though its battle song is present.
    check(tuple(ds[h['SLOT_CODES'] + i * 4:h['SLOT_CODES'] + i * 4 + 4] for i in range(7)) ==
          (b'AREE', b'AE2E', b'A6BE', b'A3XE', b'B4WE', b'B4BE', b'BR4J'), 'Slot-2 cartridge IDs')
    check(word(ds, h['SLOT_TEST'] + 0x60) & 255 == 6 and word(ds, h['SLOT_TEST'] + 0x64) & 255 == 11, 'excluded Slot-2 index')
    check(word(ds, h['SLOT_SET'] + 0x60) == h['SLOT_FLAGS'] + word(ds, h['ARM9'] + 8) - word(ds, h['ARM9']), 'cartridge flag table')
    for i, song in enumerate((37, 38, 39, 39, 40, 40, 41)):
        test = h['SLOT_BATTLE'] + 12 + i * 14
        check(half(test) == 0x2100 + half(h['SLOT_FLAGS'] + 2 * i), 'cartridge flag test')
        check(half(test + 8) == 0x2000 + song, 'alternate battle cue')
        check(word(ds, entry(0, song)) == song - 1 and half(entry(0, song) + 4) == 81, 'alternate music file and bank')
    print('Double Team DS: five alternate Virus Busting themes')


def objects(sprite, frame, index, name):
    """A sprite's palette and one list of its frame's objects, each with its tiles."""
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


def portrait(src, dst, name):
    """Compare every visible object in all three sequences, including its palette, timing and tile bytes."""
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
            check(objects(src, frame, 0, name) == objects(dst, 4, index, name), name + ' frame')
            count += 1
            step += 3
            if flags & 0x80:
                check(dst[step:step + 3] == b'\xff' * 3, name + ' terminator')
                break
            frame += 20
    return count


def navis(ds, view, files, h):
    """The DS's own bodies of lists 6 and 8's Navis, and all their portraits."""
    bodies = word(view, h['VIEW_LISTS'] + 6 * 4) - BUS
    faces = word(view, h['VIEW_LISTS'] + 8 * 4) - BUS
    slots = (60, 62, *range(64, 79))
    frames = 0
    for i in slots:
        folder = 'b' if 64 <= i <= 68 else 'k' if i in (70, 72, 73, 74) else 'a'
        if folder == 'b' or i == 62:
            name = f'data/rom/{folder}/man{i + 0x50:x}.bin'
            lo, hi = files[name]
            dest = word(view, bodies + i * 4) - BUS
            check(view[dest:dest + hi - lo] == ds[lo:hi], name)
        name = f'data/rom/{folder}/face{i + 0x50:x}.bin'
        lo, hi = files[name]
        dest = word(view, faces + i * 4) - BUS
        frames += portrait(ds[lo:hi], view[dest:dest + hi - lo], name)
    print(f'Portraits: {frames} frames across {len(slots)} DS portraits, including blink and speech')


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
    navis(ds, view, files, h)
    for field, stride in (('FACES', 256), ('PALS', 32)):
        src, dest = h['SOUL_' + field], h['VIEW_' + field]
        check(ds[src:src + 12 * stride] == view[dest:dest + 12 * stride], field)
    print('Both teams: 108 original HP values, six field sprites and portraits, twelve Soul faces and palettes')


def crosses(gba, ds, view, files, h):
    # The two Bass variants use the same body and companion. Sol is DS-only.
    for key, reference in (('PL00', 0x1C9800), ('PSHL58', 0x3354F4), ('PL0D', None)):
        lo, hi = files[f'data/rom/a/{key.lower()}.bin']
        at, size = h['VIEW_' + key], h[key + '_SIZE']
        check(hi - lo == size and ds[lo:hi] == view[at:at + size], key + ' DS sprite')
        if reference is not None:
            check(gba[reference:reference + size] == ds[lo:hi], key + ' Team Colonel')
    start = h['SOL_TIME'] - 4 * 10
    gold = constants('bn5.h', 'BN5_')['CHARGE_TIMES'] - BUS + 0x68 * 10
    check(ds[start:start + 20] == gba[gold:gold + 20], 'Bass charge rows')
    src, dest = h['SOL_TIME'], h['VIEW_SOL_TIME']
    check(ds[src:src + 10] == view[dest:dest + 10] == struct.pack('<5H', *([130] * 5)), 'Sol charge row')
    print('DS Crosses: three sprite files and Gold, Silver and Sol charge rows')


def driver(ds, h):
    """The DS's sound driver's tables, and its game's for a song's volume, by the formulas the engine takes them from."""
    def levels(per):
        return [round(per * math.log10(v / 127)) for v in range(1, 128)]
    check(struct.unpack_from('<128h', ds, h['DRIVER_LEVELS']) == (-723, -722, *levels(400)[1:]), 'driver: levels')
    check(struct.unpack_from('<128h', ds, h['SONG_LEVELS']) == (-723, *levels(200)), "driver: a song's own levels")
    for name, table in (('SINE', [round(127 * math.sin(i * math.pi / 64)) for i in range(33)]), ('SHIFTS', [0, 1, 2, 4]),
                        ('ORDER', [4, 5, 6, 7, 2, 0, 3, 1, 8, 9, 10, 11, 14, 12, 15, 13]),
                        ('ATTACKS', [0, 1, 5, 14, 26, 38, 51, 63, 73, 84, 92, 100, 109, 116, 123, 127, 132, 137, 143])):
        at = h['DRIVER_' + name]
        check(ds[at:at + len(table)] == bytes(table), 'driver: ' + name.lower())
    print("DS sound driver: six tables, each by its formula or as the engine has it")


def archive(data, at=0):
    """A text archive's strings: a table of halfword offsets, each string from its own to its E6."""
    first = struct.unpack_from('<H', data, at)[0]
    offsets = struct.unpack_from(f'<{first // 2}H', data, at)
    return [data[at + a:data.index(b'\xe6', at + a)] for a in offsets]


def japan(nds, reference, gba, ds, files, h):
    """Rockman EXE 5 DS: every range the recipes check and the chips' numbers
    are Team Colonel's, every archive and portrait the file's of its name."""
    view = load_ds(nds, reference, check, b'A5TJ')
    print('Engine loader: DS alone, GBA editions, duplicate and bad digest refused')
    maps(view, ds, files)
    pieces(gba, ds, view, files, h)
    sprites(gba, ds, view, files, h)
    story(gba, ds, view, files, h)
    title(ds, view, files, h)
    navis(ds, view, files, h)
    recipes(gba, ds, view)
    b = constants('bn5.h', 'BN5_')
    fields = constants('bn6_chips.h', 'BN6_CHIP_')
    for i in range(b['CHIPS']):
        p = b['CHIP_RECORDS'] + fields['RECORD_SIZE'] * i
        abc = p + fields['ALPHA_SORT']
        check(view[p:abc] + view[abc + 2:p + 32] == gba[p:abc] + gba[abc + 2:p + 32], f'chip {i} parameters')
    print(f"Chip parameters: {b['CHIPS']} records but for their place in the alphabet")
    for name, at, count in (('chipname0', b['CHIP_NAMES_LOW'], 256), ('chipname1', h['UPPER_NAMES'], 168),
                            ('chipinf0', b['CHIP_DESCS_LOW'], 256), ('chipinf1', b['CHIP_DESCS_HIGH'], 168),
                            ('emname0', b['ENEMY_NAMES'] - BUS, 235), ('emname1', b['NAVI_NAMES'] - BUS, 145),
                            ('prgmname', constants('bn5_navicust.h', 'BN5_')['NCP_NAMES'] - BUS, 49)):
        lo, hi = files[f'data/rom/a/{name}.msg']
        check(archive(view, at) == archive(ds[lo:hi])[:count], name)
    print('Text: seven archives, string for string')
    for song in range(1, h['SFX_LAST'] + 1):
        addr = word(view, h['SONGS'] + 8 * song)
        check(not addr or h['SONGS'] < addr - BUS < h['SEQ_END'], f'song {song}')
        check(addr or not 1 <= song <= h['LAST_MUSIC'], f'song {song} missing')
    print(f"Sound: {h['LAST_MUSIC']} songs and the effects inside their region")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('nds', type=Path)
    folder = Path(os.environ.get('CYBERWORLD_ROM_DIR', '~/.cache/mmbn-ref/roms')).expanduser()
    parser.add_argument('gba', type=Path, nargs='?', default=folder / 'bn5c.gba')
    args = parser.parse_args()
    h = constants('bn5_ds.h', 'BN5_DS_')
    gba = checked(args.gba, 8 << 20, COLONEL)
    with args.nds.open('rb') as f:
        japanese = f.read(16)[12:] == b'A5TJ'
    ds = checked(args.nds, h['SIZE'], TWIN_LEADERS if japanese else DS)
    files = catalog(ds, h)
    p = h['CODE']
    print(f'{ds[p:p + 4].decode()}: {len(files)} named files, {word(ds, h["FAT_SIZE"]) // h["RECORD_SIZE"]} allocation entries')
    if japanese:
        japan(args.nds, args.gba, gba, ds, files, h)
        return
    print('Exact Team Colonel image embedded:', gba in ds)
    lo, hi = files['data/rom/ds/sound_data.sdat']
    print(f'Audio: {hi - lo} bytes, SDAT signature:', ds[lo:lo + 4] == b'SDAT')
    maps(gba, ds, files)
    chips(gba, ds, files, h)
    view = load_ds(args.nds, args.gba, check)
    print('Engine loader: DS alone, GBA editions, duplicate and bad digest refused')
    maps(view, ds, files)
    boards(gba, ds, view, h)
    pieces(gba, ds, view, files, h)
    sprites(gba, ds, view, files, h)
    story(gba, ds, view, files, h)
    title(ds, view, files, h)
    recipes(gba, ds, view)
    prepared(gba, ds, view, files, h)
    sounds(gba, ds, view, h)
    driver(ds, h)
    teams(gba, ds, view, files, h)
    crosses(gba, ds, view, files, h)


if __name__ == '__main__':
    main()
