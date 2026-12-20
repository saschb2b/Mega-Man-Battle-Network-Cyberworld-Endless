#!/usr/bin/env python3
"""Read the player's US cartridges and reconcile source tables with the running engine.

See docs/multirom/status.md. All cartridge bytes stay in memory. The report
contains numeric IDs, counts and evidence labels only.
"""
import argparse
import csv
import ctypes
import hashlib
import json
import os
from collections import Counter
from pathlib import Path
import re
import subprocess
import sys
import tempfile

import rom_pair

ROOT = Path(__file__).resolve().parents[1]
PINS = dict(re.findall(r"^BN(6|5|4|4_BLUE)_SHA1 = '([a-f0-9]{40})'", (ROOT / 'build.py').read_text(), re.M))


def check(ok, reason):
    if not ok:
        raise ValueError(reason)


def cartridges(directory):
    """Match uncompressed inputs by digest, independent of filenames."""
    files = {}
    for path in sorted(Path(directory).expanduser().iterdir()):
        if not path.is_file() or path.suffix.lower() not in ('.gba', '.nds'):
            continue
        if path.stat().st_size in (rom_pair.SIZE, 32 << 20):
            files[hashlib.sha1(path.read_bytes()).hexdigest()] = path.resolve()
    result = {}
    for game in ('6', '5', '4'):
        allowed = ('4', '4_BLUE') if game == '4' else (game,)
        path = next((files[PINS[k]] for k in allowed if PINS[k] in files), None)
        check(path, f'BN{game}: missing or unverified US cartridge in {directory}')
        result['bn' + game] = path
    return result


def prepared(path, data, at):
    """Use exactly the DS and Blue Moon adapters used at boot."""
    with rom_pair.engine_loader(path, data[at:at+4], check) as (library, slot):
        address = library.load(os.fsencode(path), slot)
        check(address, 'the engine refused ' + path.name)
        view = ctypes.string_at(address, rom_pair.SIZE)
        library.unload(slot)
        return view


def load_roms(directory):
    return load_paths(cartridges(directory))


def load_paths(paths):
    gregar, ds, four = (paths[k].read_bytes() for k in ('bn6', 'bn5', 'bn4'))
    if hashlib.sha1(four).hexdigest() == PINS['4_BLUE']:
        four = prepared(paths['bn4'], four, 0xAC)
    return dict(bn6=gregar, bn5=prepared(paths['bn5'], ds, 12), bn4=four, nds=ds)


def live(paths, binary, runs, first):
    """Select the exact verified inputs. Keep the director's test profile disposable."""
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        directory = root / 'roms'
        directory.mkdir()
        for game, path in paths.items():
            (directory / (game + path.suffix)).symlink_to(path)
        result = root / 'trace'
        env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy',
                   CYBERWORLD_CENSUS_RUNS=f'{runs},{first}')
        proc = subprocess.run([binary.resolve(), '--launcher', 'off', '--headless', '--rom-dir', directory,
                               '--rom-content', result, '--data-dir', root / 'data'], env=env, cwd=ROOT,
                              stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True)
        lines = result.read_text().splitlines() if result.exists() else []
        if proc.returncode:
            raise ValueError('\n'.join([line for line in lines if not line.startswith('@')] + proc.stderr.splitlines()[-5:]))
        return lines


def collect(roms, lines, runs, baseline, edition):
    import census_actors
    import census_audio
    import census_chips
    import census_storage
    import census_world

    report = census_chips.census(roms, lines, runs, baseline)
    sample = report['sample']
    report.update(edition=edition, audio=census_audio.census(roms), storage=census_storage.census(roms),
                  world=census_world.census(roms), actors=census_actors.census(roms, sample['trace']))
    areas = set()
    for game in census_chips.GAMES:
        for kit in report['world'][game]['kits']:
            kit['observations'] = sample['areas'][kit['id']]
            if kit['route'] == 'ordinary':
                areas.add(kit['id'])
    check(sample['areas'].keys() <= areas, 'unexpected area on ordinary layer')
    sample['unseen_ordinary_areas'] = sorted(areas - sample['areas'].keys())
    return report


def summary(report):
    sample, chips = report['sample'], report['chips']
    actors, world = report['actors']['summary'], report['world']['summary']
    audio = report['audio']
    observed = actors['observed']
    storage = report['storage']
    ds = storage['ds']
    games = ('bn6', 'bn5', 'bn4')
    lines = [
        '# ROM content and layer generation',
        '',
        f"Gregar USA, Double Team DS USA and {report['edition']} USA. The BN5 engine view is built from the DS cartridge.",
        '',
        '## What appears in generated layers',
        '',
        f"The director built {sample['layers']:,} ordinary layers over {sample['runs']:,} seeded cycles. "
        'Each cycle uses the default extras, no player choices, no inventory progression and no side trips. '
        'The trace reads installed Mystery Data, shops with a script, flames, first encounter rolls and guardians. '
        'A sighting proves placement. Zero sightings do not prove a reward is impossible.',
        '',
        '| Catalogue | Eligible IDs | Seen in Mystery Data or shops | Eligible IDs unseen |',
        '| --- | ---: | ---: | --- |',
    ]
    for game, c in chips['catalogues'].items():
        unseen = ', '.join(map(str, c['unseen'])) or 'None'
        lines.append(f"| {game.upper()} | {len(c['tiers'])} | {c['observed']} | {unseen} |")
    lines += ['', f"The sample contained {sample['ordinary_ids']} distinct ordinary IDs. Each shared ID counts "
              'in every catalogue containing it. The original pool of a shared ID is ambiguous. '
              'The combined pool is the union of BN4 and BN5.', '']
    if 'batch' in chips:
        batch = chips['batch']
        n = batch['counts']['ordinary']
        md, shop = batch['channels']['md'], batch['channels']['shop']
        lines += [f"Of the {len(batch['source_ids'])} pending BN4 records at {batch['revision']}, "
                  f"{n - len(batch['unseen'])} of {n} ordinary IDs appeared. Mystery Data held {md['distinct']} "
                  f"distinct IDs across {md['placements']} placements. Dealers listed {shop['distinct']} distinct "
                  f"IDs across {shop['placements']} entries.", '']
        labels = {'ordinary': 'Ordinary pool', 'dark_navi': 'Dark-power Navi victory',
                  'flame': 'Flame offer', 'netbattle_loan': 'NetBattle loan',
                  'real_op': 'Battle Lab Real-Op', 'excluded': 'Excluded by design'}
        lines.extend(f"- {labels.get(k, k)} ({v})" for k, v in batch['counts'].items())
        lines.append('')
    lines += [
        f"Observed {len(sample['areas'])} of {world['ordinary_kits']} ordinary area kits, "
        f"{observed['virus_families']} of {actors['engine_virus_families']} engine virus families and "
        f"{observed['distinct_guardians']} guardian identities. One kit serves the secret area and {world['liberation_kits']} serve Liberation.",
        '',
        '## Source tables',
        '',
        '| Source | Chip slots | Actor slots | Decoded maps | Floor donors | Music | Effects |',
        '| --- | ---: | ---: | ---: | ---: | ---: | ---: |',
    ]
    for g in games:
        w, a = report['world'][g]['summary'], audio[g]['counts']
        lines.append(f"| {g.upper()} | {chips[g]['records']} | {report['actors'][g]['summary']['source_ids']} | "
                     f"{w['decoded_maps']} | {w['floor_donors']} | {a['music']} | {a['effects']} |")
    lines += ['', 'Slots include placeholders, aliases, player forms and special records. Counts refer to the US sources '
              'and the prepared DS view. Shared advances are matched by result name, without assuming identical recipes.',
              '', f"The kits reference {world['layer_tile_sets']} of {world['net_tile_sets']} Net tile sets, "
              f"{world['layer_map_backgrounds']} of {world['map_backgrounds']} Net background records, "
              f"{world['layer_battle_backgrounds']} of {world['battle_backgrounds']} populated battle background IDs and "
              f"{world['layer_scripts']} of {world['animation_scripts']} identified animation scripts. "
              f"The latter total includes {world['real_world_scripts']} real-world scripts.", '',
              '## Outside ordinary generation', '']
    for g in games:
        unpaired = [r['source'] for r in chips[g]['rows'] if r['route'] == 'unpaired']
        missing = report['actors'][g]['summary']['no_recipe_virus_v1_ids']
        if unpaired:
            lines.append(f"- {g.upper()} has unpaired named chip records {', '.join(map(str, unpaired))}. "
                         'These include special records and version differences. See the per-ID table for other exclusions.')
        navis = report['actors'][g]['summary']['no_recipe_navi_v1_ids']
        if navis:
            lines.append(f"- {g.upper()} has no independent Navi recipe for source IDs {', '.join(map(str, navis))}.")
        if missing:
            lines.append(f"- {g.upper()} has no virus family recipe for V1 IDs {', '.join(map(str, missing))}.")
        for field in ('requested_themes_without_slot', 'failed_fixed_ids', 'standalone_pack_failures'):
            if audio[g][field]:
                lines.append(f"- {g.upper()} {field.replace('_', ' ')} {audio[g][field]}.")
    a5 = audio['bn5']['counts']
    lines += [
        f"- The PET Jukebox sound test plays {a5['voice_calls']} DS voice calls and {a5['streams']} stereo stream on demand.",
        f"- BN4 reserves {report['world']['bn4']['summary']['special_battle_backgrounds']} battle backgrounds for Duo and the tournaments.",
        f"- Of {len(ds['files']):,} DS file slots, {ds['by_overlap']['all']} are fully within loader input ranges, "
        f"{ds['by_overlap']['part']} partially overlap and {ds['by_overlap']['none']:,} have no overlap. "
        'Staging does not establish use in play.',
        '', '## Reading the files', '',
        'The CSV indexes cover chips, actors, maps, audio and layers. Chip sightings give the first seed, '
        'depth and area by channel. The layer index lists all chips and first encounter IDs for each seed. '
        'Actor counts refer to first encounters and guardian slots. The audio index records direct references. '
        'The JSON storage section accounts for the complete DS file allocation and '
        'the intervening ranges. It checks all ten sprite lists per view, with the final list ending at the first '
        'non-pointer. It also scans every aligned GBA word against the project symbol index. Pointer-shaped values '
        'can be accidental. Unidentified bytes cannot be counted as unused assets. BN4 NaviCust records, '
        'unmapped data, untraced script branches and native code reached during play are outside the classified totals.',
        '', '## Live installer and playback checks', '',
    ]
    if sample.get('verification'):
        lines.extend([sample['verification'], ''])
    lines.extend('- ' + line for line in report['engine'] if line and 'pending source IDs' not in line)
    return '\n'.join(lines) + '\n'


def observations(report, directory):
    """Flat indexes for checking a source ID without loading the complete trace."""
    def ids(values):
        return ' '.join(map(str, values))

    def table(name, keys, rows):
        with (directory / (name + '.csv')).open('w', newline='') as f:
            writer = csv.writer(f)
            writer.writerow(keys.split())
            writer.writerows(rows)

    games = ('bn6', 'bn5', 'bn4')
    table('layers', 'seed depth area biome catalogue older_percent md shop flame first_foes guardian', (
        [r['seed'], r['depth'], r['area'], r['biome'], r['catalogue'], r['older_percent'],
         ids(r['md']), ids(r['shop']), ids(r['flame']), ids(r['foe']), r['guardian']]
        for r in report['sample']['trace']))
    actors, maps, sounds = [], [], []
    for g in games:
        a = report['actors'][g]
        observed = a['observed']
        foe = Counter()
        for row in observed['foes']:
            foe[row['source_id']] += row['count']
        guards = Counter()
        for row in observed['guardians']:
            guards[row['source_v1_id']] += row['count']
        for r in a['rows']:
            actors.append([g, r['id'], r['kind'], r['version'], r['coverage'], ids(r.get('engine_ids', [])),
                           ids(r['routes']), foe[r['id']], guards[r['id']]])
        for m in report['world'][g]['maps']:
            maps.append([g, m['group'], m['number'], m['state'], m.get('tile_set'), m.get('layer_tile_set'),
                         ids(f'{key}={ids(kits)}' for key, kits in m['roles'].items()), ids(m.get('other_uses', []))])
        music = report['audio'][g]
        roles = ('jukebox', 'layer_themes', 'battle_themes', 'guardian_prelude', 'win_themes',
                 'liberation_themes', 'bracket_theme', 'final_battle_theme')
        slots = dict(music['theme_slot_pairs'] + music['fixed_slot_pairs'])
        for kind in ('music', 'effects', 'silence', 'empty'):
            for i in music['mp2k'][kind]:
                uses = [key for key in roles if i in music[key]]
                uses.extend(key for key, hits in music['effect_references'].items() if i in hits)
                sounds.append([g, i, kind, ids(uses), slots.get(i), i in music['standalone_pack_failures']])
    archive = report['audio']['bn5']['sdat']
    calls = sorted(i for group in archive['voice_calls_by_bank'].values() for i in group)
    sounds.extend(['bn5', i, 'voice', 'sound_test', slot, ''] for slot, i in enumerate(calls, 1))
    sounds.extend(['bn5', row['id'], 'stream', 'sound_test', 0, ''] for row in archive['streams'])
    table('actors', 'game id kind version coverage engine_ids routes first_encounter_hits guardian_hits_by_v1', actors)
    table('maps', 'game group number state tile_set_offset tile_set_used_by_layers kit_roles other_uses', maps)
    table('audio', 'game id kind references assigned_slot pack_failed', sounds)


def write_report(report, directory):
    directory.mkdir(parents=True, exist_ok=True)
    observations(report, directory)
    (directory / 'report.md').write_text(summary(report))
    with (directory / 'census.json').open('w') as f:
        json.dump(report, f, separators=(',', ':'))
    with (directory / 'chips.csv').open('w', newline='') as f:
        out = csv.writer(f)
        channels = ('md', 'shop', 'flame')
        out.writerow(['game', 'source', 'class', 'codes', 'registry', 'run_id', 'route', 'in_baseline_batch'] +
                     [f'{c}_{k}' for c in channels for k in ('count', 'seed', 'depth', 'area')])
        batch = report['chips'].get('batch', {}).get('source_ids', [])
        for g in ('bn6', 'bn5', 'bn4'):
            for r in report['chips'][g]['rows']:
                obs = report['sample']['awards'].get(r['run_id'], {})
                values = []
                for key in channels:
                    values.append(obs.get('counts', {}).get(key, 0))
                    values.extend(obs.get('first', {}).get(key, {}).get(k) for k in ('seed', 'depth', 'area'))
                out.writerow([g, r['source'], r['library_class'], r['codes'], r['registry'], r['run_id'],
                              r['route'], g == 'bn4' and r['source'] in batch, *values])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--rom-dir', type=Path, default=Path(os.environ.get('CYBERWORLD_ROM_DIR', '~/.cache/mmbn-ref/roms')))
    parser.add_argument('--host', type=Path, default=ROOT / 'build/host/cyberworld')
    parser.add_argument('--out', type=Path, default=ROOT / '.build/census')
    parser.add_argument('--runs', type=int, default=16, help='ordinary nineteen-layer cycles')
    parser.add_argument('--first', type=int, default=0, help='first seed index, zero-based')
    parser.add_argument('--bn4-baseline', help='compare previously pending BN4 rows at this git revision')
    args = parser.parse_args()
    check(0 < args.runs <= 10000 and 0 <= args.first <= 10000, 'invalid run count or first index')
    paths = cartridges(args.rom_dir)
    roms = load_paths(paths)
    lines = live(paths, args.host, args.runs, args.first)
    edition = 'Blue Moon' if roms['bn4'][0xAC:0xB0] == b'B4BE' else 'Red Sun'
    report = collect(roms, lines, args.runs, args.bn4_baseline, edition)
    write_report(report, args.out)
    print(summary(report))


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(f'rom_census: {error}')
