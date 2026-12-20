"""Reconcile each enemy ID with the install lists and the encounter generator.

IDs are local to each game. Read only the mapped US tables in docs/rom/battle.md,
docs/rom/virus-families.md, docs/rom/bn5-battles.md and docs/rom/bn4.md.
The host's numeric encounter-tags measurements are independent cross-checks.
"""
from collections import Counter, defaultdict
from itertools import takewhile
from pathlib import Path
import re
import struct

from bn4_blue import BUS, encounters, pointer
import encounter_tags

SRC = Path(__file__).resolve().parents[1] / 'src'
GAMES = ('bn6', 'bn5', 'bn4')
NUMBER = r'(?:0x[0-9A-Fa-f]+|[0-9]+)'


def _read(path):
    return (SRC / path).read_text(encoding='utf-8')


def _match(pattern, text):
    match = re.search(pattern, text, re.S)
    if not match:
        raise ValueError(f'actor census: missing C declaration matching {pattern}')
    return match[1]


def _array(text, name):
    return _match(r'\b' + name + r'\[\]\s*=\s*\{(.*?)\};', text)


def _constants():
    constants = {}
    headers = ('bn4', 'bn4_navis', 'bn5', 'bn5_darkmega', 'bn6_families',
               'xvirus_recipe', 'xnavi_recipe', 'xnavi_player')
    for path in ['layer/guardians.h'] + [f'emu/{header}.h' for header in headers]:
        for name, value in re.findall(r'^#define\s+(\w+)\s+(' + NUMBER + r')u?\b', _read(path), re.M):
            constants[name] = int(value, 0)
    constants['XN_MORE_IDS'] = constants['XN_BN4_FIRST_ID'] + 4 * constants['XN_BN4_SEATS']
    return constants


def _layout(field):
    return int(_match(r'\.' + field + r'\s*=\s*(?:\{\s*)?(' + NUMBER + ')', _read('core/rom.c')), 0)


def _recipes(game, kind, constants):
    """Only take recipes named by the active list, never controls or held entries."""
    name = f'x{kind}_{game}'
    text = _read(f'emu/{name}.c')
    symbols = re.findall(r'&(\w+)', _array(text, name))
    if not symbols or len(symbols) != len(set(symbols)):
        raise ValueError(f'actor census: invalid install list {name}')
    for symbol in symbols:
        body = _match(r'\b' + symbol + r'\s*=\s*\{(.*?)\n\};', text)
        first = _match(r'\.first_id\s*=\s*([^,]+),', body)
        base, delta = first.split('+')
        first = constants[base.strip()] + int(delta, 0)
        ai = int(_match(r'\.ai\s*=\s*(' + NUMBER + ')', body), 0)
        family = int(_match(r'\.src_ai\s*=\s*(' + NUMBER + ')', body), 0)
        ids = _match(r'\.names\s*=\s*\{([^}]+)\}', body)
        ids = [int(i, 0) for i in re.findall(NUMBER, ids)]
        n = constants['XV_VERSIONS'] if kind == 'virus' else int(_match(r'\.versions\s*=\s*(\d+)', body))
        if not 0 < n <= len(ids) or not all(ids[:n]):
            raise ValueError(f'actor census: incomplete source IDs in {symbol}')
        yield family, ai, first, ids[:n], bool(re.search(r'\.summoned\s*=\s*true', body))


def _source_rows(game, data, constants):
    if game == 'bn4':
        start = constants['BN4_ENEMY_STATS'] - BUS
        for i in range(constants['BN4_ENEMY_COUNT']):
            p = start + i * constants['BN4_ENEMY_STAT_SIZE']
            # Type is its first-kind object routine. Neither the sprite list
            # nor the sprite number alone can distinguish BN4's enemies.
            typ, kind, sprite, version = struct.unpack_from('4B', data, p + constants['BN4_ENEMY_TYPE'])
            yield dict(id=i, version=version, type=typ, sprite_list_offset=kind, sprite=sprite)
        return
    # tools/xrecipe_family.py's BN5 nids, ending at DarkMegaMan SP.
    count = constants['BN6_ENEMY_IDS_COUNT'] if game == 'bn6' else constants['BN5_DARKMEGA_SP'] + 1
    start = _layout('enemy_ids') if game == 'bn6' else constants['BN5_ENEMY_IDS'] - BUS
    for i in range(count):
        version, typ, ai = struct.unpack_from('3B', data, start + 3 * i)
        yield dict(id=i, version=version, type=typ, ai=ai)


def _classify(game, row):
    i = row['id']
    if game == 'bn4':
        if not i:
            return 'player'
        if i <= 126:
            return 'virus'
        if 220 <= i <= 223:
            return 'black_earth'
        if 128 <= i <= 230:
            return 'navi'
        return 'other'
    if row['type'] == 2:
        return 'player_enemy' if game == 'bn5' and row['ai'] == 23 else 'player_kind'
    if row['ai'] == 0:
        return 'other'
    if row['type'] == 1:
        return 'navi'
    if row['type'] == 0:
        return 'virus' if 1 <= row['ai'] <= (29 if game == 'bn6' else 30) else 'other'
    raise ValueError(f'actor census: {game} enemy {i} has unknown actor type')


def _rows(game, data, constants):
    rows = list(_source_rows(game, data, constants))
    seen = {}
    for row in rows:
        i = row['id']
        # BN6 and BN5 have repeated triples even among the Navi slots.
        # BN4 has repeated complete stat records. Do not count these as foes.
        if game == 'bn4':
            size = constants['BN4_ENEMY_STAT_SIZE']
            start = constants['BN4_ENEMY_STATS'] - BUS + i * size
            key = bytes(data[start:start + size])
        else:
            key = row['type'], row['ai'], row['version']
        if key in seen:
            if game == 'bn5' and i == constants['BN5_DARKMEGA_V1']:
                # Two V1 IDs. The engine names the second.
                rows[seen[key]].update(kind='duplicate', duplicate_of=i)
            else:
                row.update(kind='duplicate', duplicate_of=seen[key])
                continue
        seen[key] = i
        row['kind'] = _classify(game, row)
    return rows


def _virus_names(game, data, rows, constants):
    # A name alone does not establish a playable enemy. Distinguish the
    # table ending from a blank entry, even on aliases and non-battle IDs.
    if game == 'bn6':
        names = _match(r'\.enemy_names\s*=\s*\{([^}]+)\}', _read('core/rom.c'))
        archives = [int(i, 0) for i in re.findall(NUMBER, names)]
    elif game == 'bn5':
        archives = [constants['BN5_ENEMY_NAMES'] - BUS, constants['BN5_NAVI_NAMES'] - BUS]
    else:
        archives = [constants['BN4_ENEMY_NAMES'] - BUS]
    for row in rows:
        page, i = divmod(row['id'], 256)
        base = archives[page]
        if i >= struct.unpack_from('<H', data, base)[0] // 2:
            row['name_entry'] = 'outside_archive'
            continue
        at = base + struct.unpack_from('<H', data, base + 2 * i)[0]
        name = bytes(takewhile(lambda b: b < 0xE5, data[at:at + 64]))
        row['name_entry'] = 'text' if any(name) else 'empty'
        if row['kind'] != 'virus' or row['version']:
            continue
        # The games share letters, digits and spaces through 0x3F.
        # Compare V1 in memory only, as xbattles.c does for BN5 and BN6.
        if not name or max(name) >= 0x40:
            raise ValueError(f"actor census: check {game} V1 name encoding at ID {row['id']}")
        yield row, name


def _shared(roms, rows, constants):
    by_name = defaultdict(list)
    result = {}
    for game in GAMES:
        for row, name in _virus_names(game, roms[game], rows[game], constants):
            family = row.get('ai', row['type'])
            if by_name[name]:
                result[game, family] = list(by_name[name])
            by_name[name].append(dict(game=game, v1_id=row['id']))
    return result


def _maps(game):
    """NetAreaDef.battles/first/nmaps and .xbattles (src/core/rom.c)."""
    text = _read('core/rom.c')
    if game == 'bn6':
        areas = _match(r'\.net_area\s*=\s*\{(.*?)\n\s*\},', text)
        for area, fields in enumerate(re.findall(r'^\s*\{\s*([^{}\n]+)', areas, re.M)):
            group, start, count = [int(v, 0) for v in fields.split(',')[6:9]]
            for slot in range(start, start + count):
                yield area, group, slot
    else:
        areas = _array(text, 'bn5_areas')
        for area, slots in enumerate(re.findall(r'\.xbattles\s*=\s*\{(.*?)\}\s*\}', areas)):
            for group, slot in re.findall(r'\{\s*(0x\w+),\s*(\d+)', slots):
                yield area, int(group, 0), int(slot)


def _map_pointer(data, address):
    if 0 <= address <= len(data) - 4:
        start = pointer(data, address)
        if 0 <= start <= len(data) - 4:
            return start
    raise ValueError(f'actor census: invalid battle pointer at {address:#x}')


def _map_records(game, data, constants):
    """formations.c and xrecords.c. Count each record once per area."""
    table = _layout('encounters') if game == 'bn6' else constants['BN5_BATTLE_TABLES'] - BUS
    seen = set()
    for area, group, slot in _maps(game):
        for stage in range(4 if game == 'bn6' else 1):
            groups = _map_pointer(data, table + 8 * stage + 4)
            maps = _map_pointer(data, groups + 4 * (group - 0x80))
            first = _map_pointer(data, maps + 4 * slot)
            for record in range(first, first + 64 * 16, 16):
                if record + 16 > len(data) or data[record] == 255:
                    break
                if (area, record) in seen:
                    continue
                seen.add((area, record))
                at = pointer(data, record + 12)
                foes = []
                # Some conditional slots in the DS view have no list.
                for p in range(at, at + 16 * 4, 4):
                    if not 0 <= p <= len(data) - 4:
                        break
                    kind, panel, enemy = struct.unpack_from('<BBH', data, p)
                    if kind == 0xF0:
                        break
                    if kind == 0x11:
                        foes.append((enemy, panel))
                gate = data[record + 7]
                yield area, foes, (gate != 1 if game == 'bn6' else gate == 0)


def _bn4_records(data):
    # visitor_families.c tally_bn4: 21 net groups. The normalized Blue
    # Moon image still uses its own XRomLayout.map_table pointer tree.
    red, blue = _read('core/rom.c').split('static const XRomLayout blue_moon =')
    layout = blue if data[0xAC:0xB0] == b'B4BE' else red
    maps = int(_match(r'\.map_table\s*=\s*(' + NUMBER + ')', layout), 0)
    lists = set()
    total = mapped = 0
    for group, _, _, entities in encounters(data):
        total += 1
        if pointer(data, maps + 4 * group) >= 0:
            mapped += 1
            lists.add(bytes(entities))
    counts = Counter(i for entities in lists for i, _, _, kind in struct.iter_unpack('4B', entities) if kind == 1)
    return counts, dict(records=total, mapped_records=mapped, unique_entity_lists=len(lists))


def _placements(game, data, rows, constants, forms, xforms):
    if game == 'bn4':
        counts, result = _bn4_records(data)
    else:
        counts, observed, expected = Counter(), Counter(), Counter()
        total = 0
        for area, foes, admitted in _map_records(game, data, constants):
            total += 1
            if not admitted or not foes:
                continue
            counts.update(i for i, _ in foes)
            observed[area, tuple((rows[i]['engine_ids'][0], p) for i, p in foes)] += 1
        if game == 'bn6':
            for area, group in forms.items():
                for form in group:
                    expected[area, tuple((i, p) for i, p, *_ in form['ents'])] += 1
        else:
            for area, group in xforms.items():
                for form in group:
                    expected[area, tuple((i, (x + 1) | ((y + 1) << 4)) for _, _, i, x, y in form)] += 1
        if expected != observed:
            raise ValueError(f'actor census: {game} translated lists differ from tools/encounter_data/tags.tsv')
        result = dict(area_records=total, checked_formations=sum(expected.values()))
    coverage = Counter()
    for i, count in counts.items():
        rows[i]['source_placements'] = count
        coverage[rows[i]['coverage']] += count
    return dict(**result, distinct_ids=len(counts), placements=sum(counts.values()), placements_by_coverage=dict(coverage))


def _register(game, rows, constants):
    """One indexed source ID can supply several versions in the engine."""
    for row in rows:
        row.update(coverage='outside_roster', routes=[])
        if row['kind'] not in ('virus', 'navi', 'player_enemy', 'black_earth'):
            continue
        if game == 'bn6':
            row.update(coverage='native', engine_ai=row['ai'], engine_ids=[row['id']])
        else:
            row['coverage'] = 'no_recipe'
    if game == 'bn6':
        return
    for kind in ('virus', 'navi'):
        for family, ai, first, ids, summon in _recipes(game, kind, constants):
            for grade, i in enumerate(ids):
                row = rows[i]
                if row['kind'] != kind or row.get('ai', row['type']) != family or 'engine_ids' in row:
                    raise ValueError(f'actor census: {game} {kind} recipe disagrees with source ID {i}')
                row.update(coverage='recipe', engine_ai=ai, engine_ids=[first + grade])
                if summon:
                    row['summon_only'] = True
                if kind == 'navi':
                    row['recipe_first_id'] = ids[0]
                    row['recipe_grade'] = grade
    if game == 'bn5':
        # The player-kind installer has its own list. 0x18F supplies three
        # grades, so four installed IDs must not inflate the source count.
        body = _read('emu/xnavi_darkmega.c')
        ids = re.findall(NUMBER, _match(r'\.names\s*=\s*\{([^}]+)\}', body))
        if len(ids) != constants['XN_PLAYER_VERSIONS']:
            raise ValueError('actor census: player-kind version count changed')
        for grade, value in enumerate(ids):
            row = rows[int(value, 0)]
            if row['kind'] != 'player_enemy':
                raise ValueError('actor census: unexpected source for the player-kind enemy')
            row.update(coverage='recipe', engine_ai=constants['XN_PLAYER_AI'])
            row.setdefault('engine_ids', []).append(constants['XN_PLAYER_FIRST_ID'] + grade)


def _virus_stats(game, data, row, constants, stats):
    """Read the real actor stats before accepting the measured version."""
    if game == 'bn4':
        at = constants['BN4_ENEMY_STATS'] - BUS + row['id'] * constants['BN4_ENEMY_STAT_SIZE']
        damage = constants['BN4_ENEMY_ATTACK']
    else:
        types = pointer(data, stats + 4 * row['type'])
        at = pointer(data, types + 4 * row['ai']) + row['version'] * 6
        damage = 4
    return tuple(struct.unpack_from('<H', data, at + part)[0] & 0xFFF for part in (0, damage))


def _viruses(game, data, rows, shared, constants, fams, bands):
    # The five common V1s translate to BN6's tiers in xbattles.c.
    # A same-name BN4 V1 alone provides no translation.
    stats = _layout('enemy_stats') if game == 'bn6' else constants['BN5_ENEMY_STATS'] - BUS
    common_bn6 = {entry['v1_id'] for (g, _), names in shared.items() if g == 'bn5' for entry in names}
    for row in rows:
        if row['kind'] != 'virus':
            continue
        v = row['version']
        matches = shared.get((game, row.get('ai', row['type'])))
        if matches:
            row['same_name_v1'] = matches
            if game == 'bn5':
                key = next(x['v1_id'] for x in matches if x['game'] == 'bn6')
                row.update(coverage='translated', engine_ids=[key + v // 2], routes=['territory_translation'])
            elif row['coverage'] == 'no_recipe':
                row['coverage'] = 'counterpart_only'
        if row['coverage'] not in ('native', 'recipe'):
            continue
        key = f"{game[-1]}:{row['engine_ai']:02d}"
        if key not in fams:
            raise ValueError(f'actor census: recipe {key} has no encounter tags')
        family = fams[key]
        grade = family.ver[v]
        hp, hit = _virus_stats(game, data, row, constants, stats)
        expected = grade['id'], grade['hp'], grade['hit'], family.summoned
        if (row['engine_ids'][0], hp, hit, row.get('summon_only', False)) != expected:
            raise ValueError(f"actor census: {family.key} grade {v} differs from encounter tags")
        if family.summoned:
            row['routes'].append('summon_only')
            continue
        if family.placed:
            if game != 'bn4':
                row['routes'].append('area_family')
            if not family.bound and (game != 'bn6' or family.ver[0]['id'] not in common_bn6):
                row['routes'].append('visitor_family')
        if family.bound:
            row['special_panels_only'] = True
        else:
            row['routes'].append('group_family')
            row['plain_group_acts'] = [b['act'] + 1 for b in bands if family.stage <= b['stage']
                                       and v in encounter_tags.versions(family, b)]


def _navi_routes(rows, constants):
    """Consumer pools in run.c, bracket.c, xguardian*.c and legend.c."""
    ordinary = {int(i) for i in re.findall(NUMBER, _array(_read('core/run.c'), 'navis'))}
    tournament = {int(i) for i in re.findall(NUMBER, _array(_read('layer/bracket.c'), 'pool_bn6'))}
    for row in rows['bn6']:
        if row['kind'] != 'navi':
            continue
        ai, v = row['ai'], row['version']
        if ai in ordinary or ai in (19, 20):
            row['guardian_id'] = ai
        if ai in ordinary and v < 3:
            row['routes'].append('guardian')
        if ai in tournament and v < 3:
            row['routes'].append('tournament')
        # super_boss.c and super_boss.h use different grades from ordinary guardians.
        if v in {19: (0, 1, 3), 20: (0, 2)}.get(ai, ()):
            row['routes'].append('super_boss')
    # Reverse guardian_bn5_ai (guardians.h), including the separate player kind.
    guardians5 = {19: constants['GUARDIAN_BN5_BASS'], 20: constants['GUARDIAN_NEBULA_GREY'],
                  23: constants['GUARDIAN_DARKMEGA']}
    for start, count, label in ((1, 6, 'TEAM'), (7, 6, 'OLDER'), (13, 4, 'DARKLOID'), (17, 2, 'NEBULA')):
        for k in range(count):
            guardians5[start + k] = constants[f'GUARDIAN_{label}_FIRST'] + k
    for row in rows['bn5']:
        if row['kind'] not in ('navi', 'player_enemy'):
            continue
        ai, v = row['ai'], row['version']
        if row['coverage'] != 'recipe':
            if ai <= 20 and v >= 4:
                row['coverage'] = 'outside_recipe_grades'
            continue
        if ai in guardians5:
            row['guardian_id'] = guardians5[ai]
        if ai <= 6:
            row['routes'].append('partner_guardian')
        elif ai <= 12:
            row['routes'].extend(('guardian', 'tournament'))
        elif ai <= 16 or ai == 23:
            row['routes'].append('dark_layer')
        elif ai <= 18:
            row['routes'].append('deep_guardian')
        elif ai in (19, 20) and v in (1, 2, 3):
            row['routes'].append('legend')
        elif ai == 22:
            row['routes'].append('chaos_unison')
    # A plate grants a tournament route, an xguard entry an area route.
    # The plate-less deep guardian and the legends have separate routes.
    guardians = {constants[k] for line in re.findall(r'\.xguard\s*=\s*\{([^}]+)\}', _read('core/rom.c'))
                 for k in re.findall(r'BN4_V1_\w+', line)}
    proved = _array(_read('layer/xguardian_bn4.c'), 'proved')
    seats = {constants[key] if key in constants else int(key, 0): plate for key, plate in
             re.findall(r'\{\s*(0x\w+|BN4_V1_\w+),\s*(NO_PLATE|BN4_PLATE_\w+),', proved)}
    for row in rows['bn4']:
        if row['kind'] != 'navi':
            continue
        if row['coverage'] != 'recipe':
            # docs/multirom/bn4-tournament.md and bn4_navis.h: a counterpart
            # in another game does not supply the actual BN4 battle.
            counterpart = {152: 1, 156: 9, 180: 13}.get(row['id'] // 4 * 4)
            if counterpart:
                row.update(coverage='counterpart_only', bn5_counterpart_ai=counterpart)
            continue
        first = row['recipe_first_id']
        if first not in seats:
            continue
        row['guardian_id'] = constants['GUARDIAN_BN4_FIRST'] + row['engine_ai'] - constants['XN_BN4_FIRST_AI']
        if first in guardians:
            row['routes'].append('guardian')
        if seats[first] != 'NO_PLATE':
            row['routes'].append('tournament')
        if row['type'] == constants['BN4_NAVI_TYPE_COLDMAN']:
            row['routes'].append('december_deep_guardian')
        if row['type'] == constants['BN4_NAVI_TYPE_LASERMAN']:
            row['routes'].append('deep_guardian')
        if first == constants['BN4_V1_BASS'] or (row['type'] == constants['BN4_NAVI_TYPE_DUO'] and row['recipe_grade'] > 0):
            row['routes'].append('legend')


def _observations(result, layers):
    # The trace names individual engine IDs in the first encounter and a
    # guardian number per layer (zero where absent), never its version.
    foes = Counter(i for layer in layers for i in layer['foe'])
    guardians = Counter(layer['guardian'] for layer in layers if layer['guardian'])
    totals = Counter()
    seen, seen_guardians = set(), set()
    for game in GAMES:
        game_foes, game_guardians, families = [], [], set()
        for row in result[game]['rows']:
            if row['coverage'] not in ('native', 'recipe'):
                continue
            for i in row['engine_ids']:
                if i in seen:
                    raise ValueError(f'actor census: duplicate engine ID {i}')
                seen.add(i)
                if foes[i]:
                    game_foes.append(dict(engine_id=i, source_id=row['id'], count=foes[i]))
                    if row['kind'] == 'virus':
                        families.add(row['engine_ai'])
            g = row.get('guardian_id')
            if g and row['version'] == 0:
                if g in seen_guardians:
                    raise ValueError(f'actor census: duplicate guardian {g}')
                seen_guardians.add(g)
                if guardians[g]:
                    game_guardians.append(dict(guardian_id=g, source_v1_id=row['id'], count=guardians[g]))
        counts = dict(foe_placements=sum(f['count'] for f in game_foes), distinct_foe_ids=len(game_foes),
                      virus_families=len(families), guardian_layers=sum(g['count'] for g in game_guardians),
                      distinct_guardians=len(game_guardians))
        totals.update(counts)
        result[game]['observed'] = dict(**counts, foes=game_foes, guardians=game_guardians)
    if foes.keys() - seen or guardians.keys() - seen_guardians:
        raise ValueError(f'actor census: unknown foes {foes.keys() - seen}, guardians {guardians.keys() - seen_guardians}')
    result['summary']['observed'] = dict(layers=len(layers), **totals)


def _summary(rows, include_ids=True):
    viruses = [r for r in rows if r['kind'] == 'virus' and not r['version']]
    navis = [r for r in rows if r['kind'] == 'navi' and not r['version']]
    result = {
        'source_ids': len(rows),
        'by_kind': dict(Counter(r['kind'] for r in rows)),
        'by_coverage': dict(Counter(r['coverage'] for r in rows)),
        'engine_ids_from_recipes': sum(len(r['engine_ids']) for r in rows if r['coverage'] == 'recipe'),
        'virus_families': len(viruses),
        'engine_virus_families': sum(r['coverage'] in ('native', 'recipe') for r in viruses),
        'virus_families_by_coverage': dict(Counter(r['coverage'] for r in viruses)),
        'virus_families_by_route': dict(Counter(route for r in viruses for route in r['routes'])),
        'navi_families': len(navis),
        'navi_families_by_coverage': dict(Counter(r['coverage'] for r in navis)),
        'guardian_identities': len({r['guardian_id'] for r in rows if 'guardian_id' in r}),
        'plain_group_families_by_act': [len({r['engine_ai'] for r in rows if act in r.get('plain_group_acts', [])})
                                         for act in range(1, 8)],
    }
    if not include_ids:
        return result
    return {
        **result,
        'no_recipe_ids': [r['id'] for r in rows if r['coverage'] == 'no_recipe'],
        'no_recipe_virus_v1_ids': [r['id'] for r in viruses if r['coverage'] == 'no_recipe'],
        'no_recipe_navi_v1_ids': [r['id'] for r in navis if r['coverage'] == 'no_recipe'],
        'counterpart_only_ids': [r['id'] for r in rows if r['coverage'] == 'counterpart_only'],
        'no_direct_route_ids': [r['id'] for r in rows if r['coverage'] in ('native', 'recipe') and not r['routes']],
    }


def census(roms, layers=None):
    """Inspect the verified views and optionally join census_chips' sampled layers."""
    constants = _constants()
    rows = {g: _rows(g, roms[g], constants) for g in GAMES}
    shared = _shared(roms, rows, constants)
    fams, bands, _, forms, _, xforms, _ = encounter_tags.load()
    for game in GAMES:
        _register(game, rows[game], constants)
        _viruses(game, roms[game], rows[game], shared, constants, fams, bands)
    _navi_routes(rows, constants)
    result = {
        'scope': {
            'ids': 'All enemy table slots, including duplicate triples or records, player kinds and unknown rows. '
                   'BN4 uses object type, BN5 and BN6 use (type, AI). Versions are zero-based. '
                   'Name entries describe archive slots, which can differ from the displayed name.',
            'families': 'Source counts include counterparts in each game, reserved Navi IDs and in-battle summons. '
                        'Other slots include BN6 virus AIs 30–31, BN5 AIs 33–34 and BN4 late records outside the roster. '
                        'Duplicate refers only to the same ID triple or complete BN4 stat row.',
            'coverage': 'Native means present in BN6. Recipe means named by the active install list. '
                        'A counterpart alone supplies no source fight. BN5 translations use a BN6 family '
                        'at half the version index, rounded down.',
            'records': 'Source placements count occurrences before scaling. BN6 and BN5 lists are checked '
                       'by area, foe ID and panel against tools/encounter_data/tags.tsv. '
                       'BN4 distinct mapped lists inform visitor roles and stages. '
                       'BN4 areas draw ordinary battles from BN6. Missing placement counts are zero.',
            'routes': 'Static consumers, conditional on run settings, seed and pacing. Family routes describe a pool, '
                      'with grades selected by the encounter rules. Summons and Chaos Unison are in-battle uses. '
                      'An empty list means no route established here.',
            'plain_group_acts': 'Individual grades eligible in measured first-cycle normal groups, acts 1–6 and Nest 7. '
                                'Team composition, pressure, cost and rolls can still rule them out. '
                                'Other modes have different limits.',
            'observed': 'First encounters and placed guardians only, when a layer trace is supplied. '
                        'Foes are credited to the engine implementation. BN5 translations count once under BN6. '
                        'Guardian IDs identify the actor family without proving its grade.',
            'exceptions': 'BN5 AI 21 lends code to AI 13 but has no separate recipe. BN5 versions outside the active recipe '
                          'include DS and sixth slots. BN4 Black Earth pairs at 220 and 222 sit beyond the six-grade viruses. '
                          'Source IDs and recipe grades differ for BN4 Bass and BN5’s player-kind enemy.',
        },
        'summary': _summary([row for values in rows.values() for row in values], include_ids=False),
    }
    for game in GAMES:
        scan = _placements(game, roms[game], rows[game], constants, forms, xforms)
        result[game] = dict(summary=_summary(rows[game]), record_scan=scan, rows=rows[game])
    if layers is not None:
        _observations(result, layers)
    return result
