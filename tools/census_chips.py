"""Reconcile every chip slot with installed IDs and observed director output."""
from collections import Counter, defaultdict
from pathlib import Path
import re
import struct
import subprocess

from bn5_ds import constants, word
import xreg_bn4

ROOT = Path(__file__).resolve().parents[1]
GAMES = ('bn6', 'bn5', 'bn4')
NETS = (*GAMES, 'combined')
BUS = 0x08000000
FIELDS = constants('bn6_chips.h', 'BN6_CHIP_')
DS = constants('bn5_ds.h', 'BN5_DS_')
HOW = re.findall(r'^\s*XREG_(\w+),', (ROOT / 'src/core/xchips_registry.h').read_text(), re.M)


def check(ok, where):
    if not ok:
        raise ValueError(f'census: {where}')


def pending(revision):
    """Compare with the specified registry before a batch was implemented."""
    if not revision:
        return set()
    ref = subprocess.check_output(['git', 'rev-parse', '--verify', '--end-of-options', revision + '^{commit}'],
                                  cwd=ROOT, text=True).strip()
    registry = subprocess.check_output(['git', 'show', ref + ':src/core/xchips_registry_bn4.c'], cwd=ROOT, text=True)
    return {int(i) for i in re.findall(r'\{\s*(\d+),\s*\d+,\s*XREG_PENDING\b', registry)}


def trace(lines, runs):
    sources = {g: [] for g in GAMES}
    pools = {g: {} for g in NETS}
    layers = []
    summary = []
    for line in lines:
        if not line.startswith('@'):
            summary.append(line)
            continue
        tag, *values = line[1:].split()
        nums = list(map(int, values))
        if tag == 'chip':
            game, i, cls, codes, target, how, dark = nums
            rows = sources[f'bn{game}']
            check(i == len(rows) and -1 <= how < len(HOW), line)
            rows.append(dict(source=i, library_class=cls, codes=codes, run_id=target or None,
                             registry=HOW[how].lower() if how >= 0 else None, dark=bool(dark)))
        elif tag == 'pool':
            net, target, tier = nums
            pool = pools[NETS[net]]
            check(target not in pool and 0 <= tier < 5, line)
            pool[target] = tier
        elif tag == 'layer':
            seed, depth, area, biome, net, share, foreign, guardian = nums
            check(depth == len(layers) % 19 + 1 and (depth == 1 or seed == layers[-1]['seed']), line)
            layers.append(dict(seed=seed, depth=depth, area=area, biome=biome, catalogue=NETS[net],
                               older_percent=share, foreign_record=bool(foreign), guardian=guardian,
                               md=[], shop=[], flame=[], foe=[]))
        else:
            check(tag in ('md', 'shop', 'flame', 'foe') and layers and len(nums) == 1, line)
            layers[-1][tag].append(nums[0])
    check(len(layers) == runs * 19 and len({l['seed'] for l in layers}) == runs, 'incomplete layer trace')
    check(set(pools['combined']) == pools['bn4'].keys() | pools['bn5'].keys(), 'older catalogue union')
    return sources, pools, layers, summary


def placements(layers, pools):
    counts = defaultdict(Counter)
    first = defaultdict(dict)
    for layer in layers:
        for route in ('md', 'shop', 'flame'):
            for chip in layer[route]:
                if route != 'flame':
                    check(chip in pools['bn6'] or chip in pools['combined'], f'non-pool chip {chip} in {route}')
                counts[chip][route] += 1
                first[chip].setdefault(route, {k: layer[k] for k in ('seed', 'depth', 'area')})
    return {i: dict(counts=counts[i], first=first[i]) for i in sorted(counts)}


def art_pointers(data, at):
    """Count references, including reused icons, without exporting pixels."""
    result = {}
    for kind, size in (('icon', 128), ('image', 0x540), ('palette', 32)):
        p = word(data, at + FIELDS[kind.upper() + '_PTR']) - BUS
        if 0 <= p <= len(data) - size:
            result[kind] = p
    return result


def source_rows(roms, sources):
    """Cross-check the live trace against the pristine cartridges, before shared slots are reused."""
    for game, expected in zip(GAMES, (411, 424, 389)):
        data = roms[game]
        rows = sources[game]
        check(len(rows) == expected, game + ' chip count')
        cls = xreg_bn4.BN4_CLASS if game == 'bn4' else FIELDS['LIBRARY_TYPE']
        for row in rows:
            i = row['source']
            at = xreg_bn4.RECORDS[game] + i * FIELDS['RECORD_SIZE']
            check(data[at + cls] == row['library_class'] and sum(c <= 26 for c in data[at:at+4]) == row['codes'],
                  f'{game} chip record {i}')
            row['art_offsets'] = art_pointers(data, at)
            if game == 'bn5':
                raw = DS['CHIPS'] + i * DS['CHIP_SIZE']
                row['ds_class'] = roms['nds'][raw + cls]
                row['ds_codes'] = sum(c <= 26 for c in roms['nds'][raw:raw+4])
            if not i:
                continue
            # The high archive is relocated in the DS view, as in xrom_text.
            archive = DS['UPPER_NAMES'] if game == 'bn5' and i >= 256 else xreg_bn4.NAMES[game][i >> 8]
            name = xreg_bn4.name(data, game, i, archive=archive)
            row['named'] = bool(name.strip(b'\x00'))
            if row['library_class'] == 4:
                yield game, row, name


def advances(roms, sources):
    # A shared PA name is evidence of a shared result, not a proof that
    # every source recipe can be made from a particular run's folder.
    names = {}
    for game, row, name in source_rows(roms, sources):
        if game == 'bn4' and not row['run_id'] and name in names:
            row.update(run_id=names[name], shared_result=True)
        if name and row['run_id']:
            names.setdefault(name, row['run_id'])
    result = {}
    for g, header in [('bn6', 'bn6_chips.h'), ('bn4', 'bn4_battle.h')]:
        h = constants(header, g.upper() + '_PA_')
        base = h['LIST'] - BUS
        ids = []
        for k in range(h['COUNT']):
            at = word(roms[g], base + 4*k) - BUS
            check(0 <= at < len(roms[g]) - 4, g + ' PA pointer')
            target = struct.unpack_from('<H', roms[g], at + 2)[0]
            check(sources[g][target]['library_class'] == 4, g + ' PA result')
            ids.append(target)
        result[g] = dict(source_recipe_results=ids)
    for g, suffix in [('bn4', '_bn4'), ('bn5', '')]:
        code = (ROOT / f'src/core/xchips_pas{suffix}.c').read_text()
        ids = [int(i) for i in re.findall(r'\{\s*0x\w+,\s*\d+,\s*\d+,\s*(\d+),', code)]
        own = {r['run_id'] for r in sources[g] if r['registry'] == 'pa'}
        # The BN5 installer also repairs Gregar's cut Django recipe.
        allowed = own | (set(result['bn6']['source_recipe_results']) if g == 'bn5' else set())
        check(own <= set(ids) <= allowed, g + ' PA registry')
        result.setdefault(g, {})['added_recipe_results'] = ids
    return result


def route(game, row, pools, reused, flame):
    i, target, cls = row['source'], row['run_id'], row['library_class']
    if not i:
        return 'sentinel'
    if game == 'bn6' and i in reused:
        row['run_id'] = None
        return 'slot_reused'
    if cls == 4:
        return 'advance' if target else 'unpaired_advance'
    if row['registry'] in ('op', 'excluded', 'capsule'):
        return {'op': 'real_op', 'excluded': 'excluded', 'capsule': 'capsule'}[row['registry']]
    if game == 'bn4' and i == 211:
        return 'netbattle_loan'
    if game in ('bn4', 'bn5') and row['dark']:
        return 'flame' if i in flame else 'dark_navi'
    if game == 'bn5' and 187 <= i <= 198:
        return 'dark_system'
    if target in range(286, 291) or (game == 'bn4' and target in range(214, 221)):
        return 'dark_system'
    if target in pools[game]:
        return 'ordinary'
    if not row['named'] or not row['codes']:
        return 'blank_or_codeless'
    if cls == 3 or (game == 'bn5' and (281 <= i <= 290 or 315 <= i <= 318)):
        return 'special_record'
    if (game == 'bn5' and i in (310, 313, 314)) or (game == 'bn4' and i in xreg_bn4.OUT_OF):
        return 'design_hold'
    if target:
        return 'outside_catalogue'
    return 'unpaired'


def census(roms, lines, runs, baseline=None):
    rows, pools, layers, summary = trace(lines, runs)
    recipes = advances(roms, rows)
    seen = placements(layers, pools)
    ordinary = {i for i, d in seen.items() if 'md' in d['counts'] or 'shop' in d['counts']}
    reused = {r['run_id'] for r in rows['bn5'] if r['registry'] not in (None, 'same', 'alias')}
    code = (ROOT / 'src/director/darkchips.c').read_text()
    flame = {int(i) for i in re.search(r'source\[DARK_FOUR\] = \{([^}]+)', code)[1].split(',')}
    chips = {}
    for game, source in rows.items():
        for row in source:
            row['route'] = route(game, row, pools, reused, flame)
            if game == 'bn4' and row['registry'] and row['route'] != 'ordinary':
                check(row['run_id'] not in ordinary | pools['combined'].keys(), f"restricted BN4 id {row['source']}")
        arts = {k: len({r['art_offsets'][k] for r in source if k in r['art_offsets']}) for k in ('icon', 'image', 'palette')}
        chips[game] = dict(counts=Counter(row['route'] for row in source), records=len(source), distinct_art_offsets=arts,
                           recipes=recipes[game], rows=source)
    chips['catalogues'] = {g: dict(tiers=p, observed=len(ordinary.intersection(p)), unseen=sorted(p.keys() - ordinary))
                           for g, p in pools.items()}
    if baseline:
        old = pending(baseline)
        batch = [r for r in rows['bn4'] if r['source'] in old]
        check(len(old) == len(batch), 'missing baseline source IDs')
        candidates = [r['run_id'] for r in batch if r['route'] == 'ordinary']
        hits = {key: [seen.get(i, {}).get('counts', {}).get(key, 0) for i in candidates] for key in ('md', 'shop')}
        channels = {k: dict(distinct=sum(n > 0 for n in v), placements=sum(v)) for k, v in hits.items()}
        chips['batch'] = dict(revision=baseline, channels=channels, source_ids=sorted(old), counts=Counter(r['route'] for r in batch),
                              unseen=sorted(r['source'] for r in batch if r['route'] == 'ordinary' and r['run_id'] not in ordinary))
    sample = dict(ordinary_ids=len(ordinary), runs=runs, layers=len(layers), areas=Counter(l['area'] for l in layers),
                  catalogues=Counter(l['catalogue'] for l in layers), awards=seen, trace=layers)
    return dict(chips=chips, sample=sample, engine=summary)
