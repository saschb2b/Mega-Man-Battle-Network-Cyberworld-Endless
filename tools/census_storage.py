"""Physical source census. Offsets and counts only, never archive contents."""
from collections import Counter, defaultdict
import csv
from pathlib import Path
import re
import struct

import rom_rows
from bn4_faces import lz77
from bn5_ds import catalog, constants, word

ROOT = Path(__file__).resolve().parents[1]
DS = constants('bn5_ds.h', 'BN5_DS_')
BUS = 0x08000000
LAYOUT = (ROOT / 'src/core/rom.c').read_text()


def union(intervals, limit):
    out = []
    for lo, hi in sorted(intervals):
        if not 0 <= lo <= hi <= limit:
            raise ValueError(f'bad span {lo}-{hi} of {limit}')
        if lo == hi:
            continue
        if not out or lo > out[-1][1]:
            out.append((lo, hi))
        elif hi > out[-1][1]:
            out[-1] = out[-1][0], hi
    return out


def complement(intervals, limit):
    at = 0
    for lo, hi in intervals:
        if at < lo:
            yield at, lo
        at = hi
    if at < limit:
        yield at, limit


def ds_spans(ds):
    # All four sources of rom_ds_feed, including overlaps and duplicate reads.
    body = (ROOT / 'src/core/rom_ds_spans.inc').read_text().split('};', 1)[0]
    rows = re.findall(r'\{(0x\w+),(0x\w+),(0x\w+)\}', body)
    if not rows or len(rows) != body.count('{') - 1:
        raise ValueError('DS copy table format changed')
    spans = []
    for a, b, n in rows:
        src, dst, size = map(lambda x: int(x, 16), (a, b, n))
        if dst + size > 8 << 20:
            raise ValueError('DS view range')
        spans.append((src, src + size))
    picture = DS['CARD_PIX'] + 157 * 0x540
    spans.extend([(picture, picture + 0x540), (DS['SDAT'], DS['SDAT'] + DS['SOUND_BYTES']),
                  (DS['CHIPS'], DS['CHIPS'] + constants('bn5.h', 'BN5_')['CHIPS'] * DS['CHIP_SIZE'])])
    return union(spans, len(ds))


def filesystem(ds):
    """Cover every FAT slot, even anonymous overlays, and every byte outside the FAT payloads."""
    fat = word(ds, DS['FAT'])
    size = word(ds, DS['FAT_SIZE'])
    if size % DS['RECORD_SIZE'] or fat + size > len(ds):
        raise ValueError('bad Nitro FAT')
    names = defaultdict(list)
    for name, pair in catalog(ds, DS).items():
        names[pair].append(Path(name).suffix.lower().strip('.') or 'other')
    spans = ds_spans(ds)
    entries = []
    for i in range(size // DS['RECORD_SIZE']):
        lo, hi = struct.unpack_from('<II', ds, fat + i * DS['RECORD_SIZE'])
        entries.append((lo, hi, i))
    files = []
    j = 0
    for lo, hi, i in sorted(entries):
        while j < len(spans) and spans[j][1] <= lo:
            j += 1
        copied, k = 0, j
        while k < len(spans) and spans[k][0] < hi:
            copied += min(hi, spans[k][1]) - max(lo, spans[k][0])
            k += 1
        overlap = 'empty' if hi == lo else 'none' if not copied else 'all' if copied == hi-lo else 'part'
        extensions = names.get((lo, hi))
        files.append(dict(id=i, start=lo, end=hi, type=extensions.pop() if extensions else 'anonymous',
                          staged_bytes=copied, overlap=overlap))
    if any(names.values()):
        raise ValueError('named file missing from FAT')
    allocated = union([(a, b) for a, b, _ in entries], len(ds))
    return dict(bytes=len(ds), files=sorted(files, key=lambda x: x['id']), by_type=Counter(f['type'] for f in files),
                by_overlap=Counter(f['overlap'] for f in files), outside_files=list(complement(allocated, len(ds))),
                staged_bytes=sum(b-a for a, b in spans), staged=spans, unstaged=list(complement(spans, len(ds))))


def gregar(field):
    """Gregar's offset, from rom.c's first row."""
    return int(re.search(r'\.' + field + r'\s*=\s*(0x[0-9a-fA-F]+)', LAYOUT).group(1), 16)


def sprite_lists(game, data):
    """Use consecutive list starts. Table nine has no following start, so mark its bounds as inferred."""
    base = dict(bn6=gregar('sprite_lists'), bn5=DS['VIEW_LISTS'],
                bn4=rom_rows.offset(rom_rows.bn4(data), 'sprite_lists'))[game]
    starts = [p - BUS for p in struct.unpack_from('<10I', data, base)]
    if not (starts[0] == base + 40 and sorted(starts) == starts):
        raise ValueError(game + ' sprite header')
    seen = {}
    groups = []
    for category, start in enumerate(starts):
        end = starts[category + 1] if category < 9 else start + 256 * 4
        items = []
        for off in range(start, end, 4):
            ptr = word(data, off)
            addr = (ptr & 0x7FFFFFFF) - BUS
            if not 0 <= addr <= len(data) - 8:
                if category == 9:
                    break
                items.append(None)
                continue
            compressed = bool(ptr >> 31)
            if ptr not in seen:
                # Same two header formats as sprite_load (src/gfx/gfx.c).
                block = lz77(data, addr)[8:] if compressed and data[addr] == 16 else memoryview(data)[addr+4:]
                n = word(block, 0) if len(block) >= 4 else 0
                valid = n % 4 == 0 and 4 <= n <= 1024 and all(n <= word(block, k) <= len(block)-4 for k in range(0, n, 4))
                seen[ptr] = n // 4 if valid else 0
            items.append(dict(offset=addr, compressed=compressed, animation_slots=seen[ptr]))
        groups.append(dict(category=category, inferred_end=category == 9, slots=items))
    return dict(groups=groups, slots=sum(len(g['slots']) for g in groups), distinct_pointers=len(seen),
                distinct_valid_headers=sum(n > 0 for n in seen.values()), animation_slots=sum(seen.values()))


def navi_cust(roms):
    six = constants('bn6_navicust.h', 'BN6_NCP_')
    five = constants('bn5_navicust.h', 'BN5_NCP_')
    tables = [('bn6', gregar('navicust_programs'), six['RECORDS_OWN']),
              ('bn5', five['RECORDS'] - BUS, 48 * 4)]
    result = {}
    for g, base, n in tables:
        data = roms[g]
        rows = []
        for i in range(n):
            pos = base + six['RECORD'] * i
            shapes = [word(data, pos + six[key]) - BUS for key in ('RECORD_SHAPE', 'RECORD_SMALL')]
            rows.append(dict(slot=i, program=i // 4, variant=i % 4, shape_offsets=[
                p if 0 <= p <= len(data) - (49 if g == 'bn6' else 25) else None for p in shapes]))
        result[g] = dict(rows=rows, shapes=len({p for r in rows for p in r['shape_offsets'] if p is not None}))
    result['bn5']['imported_program'] = five['SOULT']
    return result


def address_map(game, data):
    """Scan every aligned word, including parts with no existing documentation.

    Aligned pointer candidates include coincidental data and Thumb addresses.
    Do not infer asset counts, lengths or usage from these alone.
    """
    anchors = defaultdict(set)
    with next((ROOT / 'docs/symbols').glob(game + '-*.csv')).open() as f:
        for row in csv.DictReader(f):
            if row['kind'] not in ('rom', 'data', 'code') or not row['address']:
                continue
            at = int(row['address'], 0) - BUS
            if 0 <= at < len(data):
                anchors[at].add(row['kind'])
    targets = Counter()
    for (ptr,) in struct.iter_unpack('<I', data):
        if BUS <= ptr < BUS + len(data):
            targets[ptr-BUS] += 1
    return dict(bytes=len(data), aligned_words=len(data)//4, anchors={k: sorted(v) for k, v in sorted(anchors.items())},
                candidate_references=sum(targets.values()), candidate_targets=len(targets),
                unidentified_targets=sorted(targets.keys() - anchors.keys()))


def census(roms):
    return dict(ds=filesystem(roms['nds']), sprites={g: sprite_lists(g, roms[g]) for g in ('bn6', 'bn5', 'bn4')},
                navicust=navi_cust(roms), addresses={g: address_map(g, roms[g]) for g in ('bn6', 'bn4')})
