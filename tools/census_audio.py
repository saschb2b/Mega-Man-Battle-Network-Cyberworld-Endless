"""Audit audio by numeric source ID, from every song row and the complete DS SDAT.

See docs/rom/sound.md, docs/rom/bn5-ds.md and docs/multirom/music.md.
Sequences, sound samples, and cartridge strings always stay in memory.
"""
from collections import Counter, defaultdict
from pathlib import Path
import re
import struct
import subprocess
import tempfile

from rom_pair import build_probe

from bn5_ds import BUS, ROOT, constants, word

GAMES = ('bn6', 'bn5', 'bn4')

# Exercise the real themed-slot allocator, fixed assignments and standalone
# packer. Read the actual edition, area and Jukebox registries, including
# their generated entries. Emit only numeric IDs, table extents and counts.
PROBE = r'''
#include "rom.c"
#include "xsong.c"
#include "jukebox_text.c"
#include "bn4_music.h"
#include "bn4_tournament.h"
#include "encounter.h"
#include "guardian_objs.h"
#include "mp2k.h"
#include "song_table.c"

/* Use a private, in-memory copy of Gregar for the installer. No core,
 * claim log, or disassembly map is needed for this isolated pass. */
static uint8_t view[ROM_SLOTS][ROM_SIZE], core[EMU_ROM_SIZE], copy[XSONG_END - XSONG_AT];
bool emu_debug_on(void) { return false; }
void claims_begin(const char *who) {}
void claims_end(void) {}
void xv_moved_add(uint32_t from, uint32_t to, uint32_t len) {}
static uint8_t *at(uint32_t addr, size_t n) {
    if (addr - BUS > sizeof core || n > sizeof core - (addr - BUS)) abort();
    return core + (addr - BUS);
}
uint32_t emu_read32(uint32_t addr) { return get32(at(addr, 4)); }
void emu_write32(uint32_t addr, uint32_t value) { put32(at(addr, 4), value); }
void emu_write_audio(uint32_t a, const void *d, const void *s, size_t n) {
    memcpy(at(a, n), d, n);
}
void emu_read_bytes(uint32_t a, uint8_t *out, uint32_t n) { memcpy(out, at(a, n), n); }

int main(void) {
    if (fread(view, 1, sizeof view, stdin) != sizeof view) return 1;
    R.data = view[SLOT_BN6];
    memcpy(core, R.data, ROM_SIZE);
    R.layout = &layouts[ROM_BN6_GREGAR_US];
    for (int g = 0; g < XROM_COUNT; ++g) {
        XR[g].data = view[1 + g];
        XR[g].layout = g == XROM_BN5_DS_US ? xrom_layout(g) : xrom_edition((const char *)XR[g].data + 0xAC);
    }
    xsong_install(XROM_BN5_DS_US, -1, -1);
    for (int i = 0; i < X.nsongs; ++i)
        printf("%d installed %d %d\n", 1 + X.song[i].rom, X.song[i].song, X.song[i].slot);
    printf("%d bracket %d\n", SLOT_BN4, BN4_SONG_BRACKET);
    printf("%d final %d\n", SLOT_BN5, BN5_SONG_FINAL_BATTLE);
    printf("%d board %d %d %d %d\n", SLOT_BN5, BN5_SONG_LIBERATION, BN5_SONG_MISSION_OPEN,
           BN5_SONG_LIB_WON, BN5_SONG_ONE_TURN_WIN);
    for (unsigned i = 0; i < sizeof XSOUNDS / sizeof *XSOUNDS; ++i) {
        int g = XSOUNDS[i].xrom, id = XSOUNDS[i].song, slot = XSOUNDS[i].slot;
        printf("%d fixed %d %d\n", g + 1, id, slot);
        if (xsong_install_at(g, id, slot) != slot || xsong_copy_of(slot, NULL) != id)
            printf("%d unassigned %d\n", g + 1, id);
    }
    for (int i = 0; i < jukebox_song_count; ++i)
        printf("%d jukebox %d\n", jukebox_songs[i].game, jukebox_songs[i].song);
    for (int k = 0; k < NET_AREAS + XAREAS_MAX; ++k) {
        const NetAreaDef *a = net_area_def(k);
        if (a && !a->held) printf("%d area %d %d\n", a->xrom, k, a->xrom ? a->xsong : a->song);
    }
    printf("%d prelude %d\n", SLOT_BN6, GUARDIAN_PRELUDE);
    for (int game = 0; game < ROM_SLOTS; ++game) {
        const XRomLayout *x = game ? XR[game - 1].layout : NULL;
        unsigned table = x ? x->song_table : R.layout->song_table;
        int n = game == SLOT_BN4 ? BN4_SONG_COUNT : game == SLOT_BN5 ? BN5_DS_SFX_LAST + 1 : BN6_SONG_COUNT;
        printf("%d table %u %d %d\n", game, table, n, MP2K_MUSIC);
        printf("%d battle %d %d\n", game, x ? x->battle_songs[0] : ENCOUNTER_SONG_BATTLE,
               x ? x->battle_songs[1] : ENCOUNTER_SONG_BOSS);
        if (x && x->prelude_song) printf("%d prelude %d\n", game, x->prelude_song);
        if (x && x->win_songs[0]) printf("%d win %d %d\n", game, x->win_songs[0], x->win_songs[1]);
        if (!x) continue;
        for (int i = 0; i < n; ++i) {
            uint32_t off = get32(view[game] + table + i * BN6_SONG_ROW) - BUS;
            if (off < ROM_SIZE && view[game][off] && !xsong_pack(game - 1, i, XSONG_AT, copy, sizeof copy))
                printf("%d unpackable %d\n", game, i);
        }
    }
}
'''


def _probe(roms):
    with tempfile.TemporaryDirectory() as work:
        program = Path(work) / 'audio'
        build_probe(program, PROBE)
        result = subprocess.run([program], input=b''.join(roms[k] for k in GAMES),
                                stdout=subprocess.PIPE, check=True)
    records = {game: defaultdict(list) for game in GAMES}
    for line in result.stdout.decode('ascii').splitlines():
        if line.startswith('song_table:'):  # song_table_grow diagnostic
            continue
        slot, field, *values = line.split()
        row = list(map(int, values))
        records[GAMES[int(slot)]][field].append(row if len(row) > 1 else row[0])
    return records


def _require(ok, reason):
    if not ok:
        raise ValueError(f'audio census: {reason}')


def _track(data, start):
    """Follow MP2K branches as xsong_track_keys does, keeping IDs only."""
    seen, programs, keys = set(), set(), {0}
    pending = [(start, 0)]
    while pending:
        pos, running = pending.pop()
        while pos not in seen:
            _require(0 <= pos < len(data), 'track bounds')
            seen.add(pos)
            cmd = data[pos]
            if cmd < 128:
                if not running:
                    raise ValueError(f'No running command at {pos}')
                cmd = running
            else:
                pos += 1
                if cmd >= 0xbd:
                    running = cmd
            if cmd <= 0xb0 or cmd == 0xb4:
                continue
            if cmd == 0xb1:
                break
            if cmd in (0xb2, 0xb3, 0xb5):
                pos += int(cmd == 0xb5)
                pending.append((word(data, pos) - BUS, running))
                if cmd == 0xb2:
                    break
                pos += 4
            elif 0xba <= cmd <= 0xc5 or cmd == 0xc8:
                if cmd == 0xbd:
                    programs.add(data[pos])
                pos += 1
            elif cmd == 0xb9:  # MEMACC, both paths of a conditional (mp2k_seq.c)
                if 6 <= data[pos] <= 17:
                    pending.append((word(data, pos + 3) - BUS, running))
                    pos += 4
                pos += 3
            elif cmd == 0xcc:
                pos += 2
            elif cmd == 0xcd:
                pos += 5 if data[pos] == 1 else 2
            elif cmd >= 0xce:
                if data[pos] < 128:
                    keys.add(data[pos])
                    pos += 1
                    if cmd >= 0xcf:
                        for _ in range(2):
                            if data[pos] < 128:
                                pos += 1
            else:
                raise ValueError(f'Unknown command {cmd}')
    return programs, keys


def _instruments(data, selections):
    """Count distinct pointers followed by a static VOICE walk, without reading sample data."""
    voices = set()
    for (bank, program), keys in selections.items():
        voice = bank + 12 * program
        _require(0 <= voice <= len(data) - 12, 'voice bounds')
        kind = data[voice]
        if kind & 0xc0:
            sub = word(data, voice + 4) - BUS
            if not kind & 0x80:
                table = word(data, voice + 8) - BUS
                keys = set(data[table:table + 128])
            voices.update(sub + 12 * k for k in keys)
        else:
            voices.add(voice)
    samples, waves = set(), set()
    for v in voices:
        _require(0 <= v <= len(data) - 12, 'subvoice bounds')
        kind, sample = data[v], word(data, v + 4)
        if kind & 0xc0 or not sample:  # nested kit = silent key, zero = empty default program
            continue
        if (kind & 7) in (0, 3):
            off = sample - BUS
            _require(0 <= off <= len(data) - 16, 'sample pointer')
            if (kind & 7) == 0:
                _require(off + 16 + word(data, off + 12) <= len(data), 'sample size')
                samples.add(off)
            else:
                waves.add(off)
    return dict(voice_groups=len({b for b, _ in selections}), selected_programs=len(selections),
                pcm_pointers=len(samples), psg_wave_pointers=len(waves))


def _mp2k(data, game, table):
    offset, count, bgm = table
    roles = dict(music=[], effects=[], empty=[], silence=[])
    selections, tracks = defaultdict(set), Counter()
    for i in range(count):
        row = offset + i * 8
        address = word(data, row)
        if address:
            _require(BUS <= address < BUS + len(data), f'{game} header {i}')
        header = address - BUS
        if not address or not data[header]:
            roles['empty'].append(i)
            continue
        if game == 'bn6' and not i:  # Gregar's silent slot, as in rom_content_audio.c
            roles['silence'].append(i)
            continue
        roles['music' if data[row + 4] == bgm else 'effects'].append(i)
        tracks[data[header]] += 1
        bank = word(data, header + 4) - BUS
        _require(0 <= bank <= len(data) - 12, f'{game} voice group {i}')
        selections[bank, 0].add(0)  # initial program and key in xsong.c
        for t in range(data[header]):
            programs, keys = _track(data, word(data, header + 8 + 4 * t) - BUS)
            for program in programs:
                selections[bank, program].update(keys)
    return {**roles, 'slots': count, 'headers_by_track_count': dict(sorted(tracks.items())), **_instruments(data, selections)}


def _recipe_effects(game):
    by_type = {}
    if game == 'bn6':
        src = (ROOT / 'src/audio/audio.c').read_text()
        by_type['screen_and_game_effects'] = sorted({int(x, 0) for x in re.findall(r'\[SFX_\w+\]\s*=\s*(0x\w+)', src)})
        return by_type
    tables = {'xvirus': 'XvSong', 'xnavi': 'XnSound' if game == 'bn5' else 'XvSong', 'xchips': 'XcSong'}
    if game == 'bn5':
        tables['soulcode'] = 'SoulSong'
    for family, kind in tables.items():
        src = (ROOT / f'src/emu/{family}_{game}.c').read_text()
        src = re.sub(r'/\*.*?\*/', '', src, flags=re.S)
        ids = set()
        for block in re.findall(rf'static const {kind}\s+\w+\[\]\s*=\s*\{{(.*?)\}};', src, re.S):
            for row in re.findall(r'\{([^{}]+)\}', block):
                ids.add(int(row.split(',')[2 if kind == 'XnSound' else 0], 0))
        if not ids:
            raise ValueError(f'No {game} {family} sound records')
        by_type[family] = sorted(ids)
    if game == 'bn5':
        by_type['soulteam'] = sorted(v for k, v in constants('soulteam.h', 'SOUL_TEAM_').items() if k.endswith('_SONG'))
    return by_type


def _programs(ds, bank, samples):
    """Follow sampled programs and drum kit keys as in rom_ds_music.c."""
    slots, selected = word(ds, bank + 56), set()
    programs = defaultdict(list)
    for k in range(slots):
        row = bank + 60 + 4 * k
        kind = ds[row]
        if not kind:
            continue
        programs[kind].append(k)
        spec = bank + struct.unpack_from('<H', ds, row + 1)[0]
        if kind == 1:
            selected.add(struct.unpack_from('<H', ds, spec)[0])
        elif kind == 16:
            for j in range(ds[spec + 1] - ds[spec] + 1):
                selected.add(struct.unpack_from('<H', ds, spec + 4 + 12 * j)[0])
        else:
            _require(kind in (2, 3), 'unknown DS program type')
    _require(selected <= set(range(samples)), 'sample ID outside wave archive')
    return dict(slots=slots, programs_by_type=dict(programs),
                samples_without_program=sorted(set(range(samples)) - selected))


def _sdat(ds, view):
    """Walk all INFO and FAT rows, including the files outside the boot staging window."""
    h = constants('bn5_ds.h', 'BN5_DS_')
    base = h['SDAT']
    _require(ds[base:base + 4] == b'SDAT', 'DS audio archive')
    info = base + word(ds, base + 24)
    fat = base + word(ds, base + 32)
    files, sizes, outside = {}, {}, []
    for i in range(word(ds, fat + 8)):
        off, size = struct.unpack_from('<II', ds, fat + 12 + 16 * i)
        _require(off + size <= word(ds, base + 8), f'DS file {i} bounds')
        files[i], sizes[i] = base + off, size
        if off + size > h['SOUND_BYTES']:
            outside.append(i)

    def half(at):
        return struct.unpack_from('<H', ds, at)[0]

    used, tables = set(), []
    for kind in range(8):
        offset = word(ds, info + 8 + 4 * kind)
        table = info + offset
        entries = [word(ds, table + 4 + 4 * i) for i in range(word(ds, table))] if offset else []
        tables.append({i: info + p for i, p in enumerate(entries) if p})

    def file(entry, signature):
        # Music wave entries carry flags above the file ID.
        i = half(entry)
        start = files[i]
        _require(ds[start:start + 4] == signature, f'DS file {i} type')
        used.add(i)
        return start

    # Music IDs and file IDs diverge at the title alias. Use INFO to
    # discover aliases independently from the converter's mapping.
    music = defaultdict(list)
    for i, entry in tables[0].items():
        file(entry, b'SSEQ')
        music[half(entry)].append(i)
    aliases = [ids for ids in music.values() if len(ids) > 1]
    converted = set(tables[0]) - {0}
    _require(set(view['music']) == converted, 'DS INFO music vs prepared MP2K table')
    _require(len(tables[1]) == 1, 'DS sequence archive count')
    archive = file(tables[1][0], b'SSAR')
    calls, empty, effects, dummies = defaultdict(list), [], [], []
    rows = word(ds, archive + 28)
    for i in range(rows):
        row = archive + 32 + 12 * i
        bank = half(row + 4)
        if word(ds, row) == 0xffffffff:
            empty.append(i)
        elif bank:
            _require(bank in tables[2], f'DS voice bank {bank}')
            calls[bank].append(i)
        elif i in (0, 100):
            dummies.append(i)
        else:
            effects.append(i)
    _require(effects == view['effects'], 'DS bank 0 vs prepared MP2K effects')
    banks = []
    for i, entry in tables[2].items():
        bank = file(entry, b'SBNK')
        wave_id = half(entry + 4)
        wave_entry = tables[3][wave_id]
        waves = file(wave_entry, b'SWAR')
        samples = word(ds, waves + 56)
        for k in range(samples):
            sample = word(ds, waves + 60 + 4 * k)
            _require(sample < sizes[half(wave_entry)] and ds[waves + sample] == 2, 'DS ADPCM wave')
        role = 'effects' if not i else 'voice' if i in calls else 'music'
        banks.append(dict(id=i, role=role, file=half(entry), wave_archive=wave_id, wave_file=half(wave_entry),
                          samples=samples, **_programs(ds, bank, samples)))
    _require({b['id'] for b in banks if b['role'] == 'music'} == {half(e + 4) for e in tables[0].values()},
             'unclassified DS program bank')
    _require(len({b['wave_archive'] for b in banks}) == len(banks), 'DS bank to wave mapping')
    streams = []
    for i, entry in tables[7].items():
        file(entry, b'STRM')
        streams.append(dict(id=i, file=half(entry), bytes=sizes[half(entry)]))
    _require(used == files.keys(), 'unclassified DS audio file')
    return dict(files=len(files), info_entries=[len(t) for t in tables], outside_staging=outside,
                music_file_by_id=[half(entry) for entry in tables[0].values()],
                music_bank_by_id=[half(entry + 4) for entry in tables[0].values()],
                music_aliases=aliases, unconverted_music_rows=[0],
                ssar_file=half(tables[1][0]), ssar_rows=rows, ssar_empty=empty, ssar_dummies=dummies,
                ssar_effects=effects, voice_calls_by_bank=dict(sorted(calls.items())),
                banks=banks, streams=streams)


def _report(game, mp2k, routes, sdat=None):
    music, effects = set(mp2k['music']), set(mp2k['effects'])
    jukebox = set(routes['jukebox'])
    _require(len(jukebox) == len(routes['jukebox']) and jukebox <= music, f'{game} Jukebox')
    aliases = {i for ids in sdat['music_aliases'] for i in ids[1:]} if sdat else set()
    fixed, installed = dict(routes['fixed']), dict(routes['installed'])
    areas = {song for _, song in routes['area']}
    battle = routes['battle'][0]
    board = routes['board'][0] if routes['board'] else []
    win = routes['win'][0] if routes['win'] else []
    themes = areas.union(battle, board, routes['prelude'], routes['bracket'], routes['final'], win)
    _require(themes <= music, f'{game} missing source theme')
    _require(installed.keys() <= music, f'{game} installed theme has no source')
    _require(len(fixed) == len(routes['fixed']), f'{game} duplicate source assignment')
    _require(fixed.keys() <= music | effects, f'{game} fixed assignment has no source')
    recipes = _recipe_effects(game)
    named = {song for row in recipes.values() for song in row}
    _require(named <= effects, f'{game} recipe has no source')
    slots = set(installed) | (set(fixed) - set(routes['unassigned']))
    assigned = effects & fixed.keys()
    counts = dict(music=len(music - aliases), effects=len(effects), jukebox=len(jukebox),
                  layer_themes=len(areas), battle_themes=len(set(battle)), fixed_effects=len(assigned),
                  recipe_effects=len(named), voice_calls=0, streams=0)
    report = dict(counts=counts, mp2k=mp2k, jukebox=sorted(jukebox),
                  outside_jukebox=sorted(music - aliases - jukebox),
                  area_song_pairs=routes['area'], layer_themes=sorted(areas), battle_themes=battle,
                  guardian_prelude=routes['prelude'], win_themes=win, liberation_themes=board,
                  bracket_theme=routes['bracket'], final_battle_theme=routes['final'],
                  theme_slot_pairs=routes['installed'], fixed_slot_pairs=routes['fixed'],
                  failed_fixed_ids=routes['unassigned'], standalone_pack_failures=routes['unpackable'],
                  requested_themes_without_slot=sorted(themes - slots) if game != 'bn6' else [],
                  effect_references=recipes, fixed_effects_without_recipe=sorted(assigned - named),
                  recipe_effects_without_fixed_slot=sorted(named - assigned) if game != 'bn6' else [],
                  effects_outside_checked_routes=sorted(effects - named - assigned))
    if sdat:
        calls = sdat['voice_calls_by_bank']
        counts.update(voice_calls=sum(map(len, calls.values())), streams=len(sdat['streams']),
                      banks=len(sdat['banks']), samples=sum(b['samples'] for b in sdat['banks']),
                      **{role + '_samples': sum(b['samples'] for b in sdat['banks'] if b['role'] == role)
                         for role in ('voice', 'music', 'effects')})
        report['sdat'] = sdat
    return report


def census(roms):
    routes = _probe(roms)
    result = {}
    for game in GAMES:
        mp2k = _mp2k(roms[game], game, routes[game]['table'][0])
        ds = _sdat(roms['nds'], mp2k) if game == 'bn5' else None
        result[game] = _report(game, mp2k, routes[game], ds)
    result['coverage'] = [
        'MP2K rows are native in BN6 and BN4. BN5 rows come from the engine view checked against SDAT. '
        'Music counts collapse file aliases. Empty rows and Gregar slot 0 are separate.',
        'Area pairs give the global NetAreaDef ID then the song. Held boards use Liberation music. '
        'BN4 inherits the BN6 guardian prelude and win cues in director_layer.c and win_song.c.',
        'Every Jukebox entry can be discovered on a layer through Mystery Data (den_music_frame and album_find). '
        'The collection and the layer seed determine the pick. Only some songs are automatic layer themes.',
        'Guest slot pairs give the source ID then the BN6 slot. The probe runs xsong_install then every '
        'XSOUNDS assignment in table order in isolation from other installers. Packing is tested separately '
        'per guest ID with xsong_pack. Neither test measures playback. See src/dev/rom_content_audio.c.',
        'Effect references cover explicit BN6 audio.c IDs and guest recipe tables including pooled BN4 Navi sounds. '
        'An unlisted ID can still play through native ROM code or another path.',
        'MP2K pointers count distinct addresses for statically selected programs, including default program 0 '
        'and candidate drum keys per track. Unreferenced data and exact note playback are outside this walk.',
        'SDAT sample IDs are zero-based within each wave archive. Voice calls are separate from bank 0 effects '
        'and have no prepared MP2K rows. The developer sound test reads the calls and stereo stream on demand.'
    ]
    return result
