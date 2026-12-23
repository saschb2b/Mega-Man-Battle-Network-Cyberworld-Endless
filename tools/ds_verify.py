#!/usr/bin/env python3
"""ds_verify.py [WHAT...] [--seconds N] [--jobs N]: the engine's DS sound
driver (src/audio/ds_*.c) against the one on the cartridge, sound by sound
(docs/rom/ds-sound.md).

WHAT: a song (hex, as --render-song names them), an effect (fx and hex: fx67),
a rule of which effect gives way (tools/dslab/check.py, SCENES), or `songs`,
`effects`, `rules`, `all`; a few of each by default.

For each: Double Team DS in an emulated DS without a screen (tools/dslab,
melonDS), a song in memory made its title's, an effect the one START plays
there, every write to the sound registers and every sample written down; the
engine's player on the same (tools/dslab/trace.c, built from src/);
tools/dslab/check.py between them: PASS or the first differences.

Needs the USA cartridge in the ROM folder (~/.cache/mmbn-ref/roms) and Docker;
the first run builds the image. Writes .build/ds-verify/. Exits 1 where one
differs."""
import argparse
import concurrent.futures
import hashlib
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROMS = os.environ.get('CYBERWORLD_ROM_DIR', os.path.expanduser('~/.cache/mmbn-ref/roms'))
LAB, WORK = os.path.join(ROOT, 'tools/dslab'), os.path.join(ROOT, '.build/ds-verify')
SONGS = [f'{n:02X}' for n in range(1, 42) if n != 10]     # (10 is the title's file again)
# the title, the net, two that part at a wave's end, the credits (a bank of their own); a wave, a wave that loops, pulses with
# vibrato, noise bent, noise with an envelope, notes tied into one, three tracks
SOME = ['01', '13', '16', '17', '1D', 'fx0C0', 'fx104', 'fx0E0', 'fx0B7', 'fx070', 'fx0AC', 'fx09D']
PLAYER = [f'src/audio/ds_{part}.c' for part in ('seq', 'channel', 'spu', 'out', 'song', 'effects')] + ['src/core/rom_ds_songs.c', 'src/core/rom_ds_music.c']
SDAT, ARCHIVE = 0xFBEC00, 41                              # src/emu/bn5_ds.h, BN5_DS_SDAT and BN5_DS_SFX_ARCHIVE
FIRST, LAST = 101, 418                                    # ... BN5_DS_SFX_FIRST and BN5_DS_SFX_LAST


def cartridge():
    for name in sorted(os.listdir(ROMS)):
        path = os.path.join(ROMS, name)
        if name.endswith('.nds') and os.path.getsize(path) == 0x2000000:
            with open(path, 'rb') as f:
                if f.read(16)[12:] == b'A5TE':
                    return path
    sys.exit('ds_verify: no Double Team DS (USA) in ' + ROMS)


def effects(path):
    """Those of the effects' own bank: the archive's other rows are voices"""
    with open(path, 'rb') as f:
        rom = f.read()

    def u32(at):
        return struct.unpack_from('<I', rom, at)[0]

    archive = SDAT + u32(SDAT + u32(SDAT + 32) + 12 + 16 * ARCHIVE)
    rows = [archive + 32 + 12 * n for n in range(FIRST, LAST + 1)]
    return [f'fx{n:03X}' for n, row in zip(range(FIRST, LAST + 1), rows) if u32(row) != 0xFFFFFFFF and not u32(row + 4) & 0xFFFF]


def rules():
    with open(os.path.join(LAB, 'check.py')) as f:
        return re.findall(r"^    '([a-z-]+)': \(", f.read(), re.M)


def image():
    """The lab, built again where one of its own files has changed"""
    made = hashlib.sha256()
    for name in ('Dockerfile', 'hooks.py', 'dshost.cpp'):
        with open(os.path.join(LAB, name), 'rb') as f:
            made.update(f.read())
    tag = 'cyberworld-dslab:' + made.hexdigest()[:12]
    if subprocess.run(['docker', 'image', 'inspect', tag], capture_output=True).returncode:
        subprocess.run(['docker', 'build', '-t', tag, LAB], check=True)
    return tag


def inside(lab, rom, tag, *command):
    name = f"{os.environ.get('CYBERWORLD_DOCKER_NAME', 'cw-ds-verify')}-{os.getpid()}-{tag}"
    return subprocess.run(['docker', 'run', '--rm', '--network', 'none', '--name', name, '-u', f'{os.getuid()}:{os.getgid()}',
                           '-v', f'{ROOT}:/src:ro', '-v', f'{WORK}:/work', '-v', f'{rom}:/rom.nds:ro', '-w', '/work', lab, *command],
                          capture_output=True, text=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('what', nargs='*')
    ap.add_argument('--seconds', type=float, default=120, help="a song's; an effect is played whole")
    ap.add_argument('--jobs', type=int, default=3)
    a = ap.parse_args()
    rom = cartridge()
    every = {'songs': SONGS, 'effects': effects(rom), 'rules': rules()}
    groups = {**every, 'all': sum(every.values(), [])}
    chosen = []
    for what in a.what or [*SOME, 'rules']:
        one = f'fx{int(what[2:], 16):03X}' if re.fullmatch('fx[0-9a-fA-F]+', what) else what.upper().zfill(2) if what not in groups['rules'] else what
        chosen += groups.get(what) or [one]
    if set(chosen) - set(groups['all']):
        sys.exit('ds_verify: no such sound: ' + ' '.join(sorted(set(chosen) - set(groups['all']))) + ' (a song 01 to 29 without 0A, an effect fx065 to fx1A2)')
    os.makedirs(WORK, exist_ok=True)
    lab = image()
    built = inside(lab, rom, 'build', 'gcc', '-O2', '-std=c11', '-Wall', '-Wextra', *(f'-I/src/src/{d}' for d in ('audio', 'core', 'emu')),
                   '-o', 'trace', '/src/tools/dslab/trace.c', *(f'/src/{c}' for c in PLAYER), '-lm')
    if built.returncode:
        sys.exit(built.stderr)

    def check(what):
        song = what in every['songs']
        number = str(int(what, 16)) if song else f'fx{int(what[2:], 16)}' if what in every['effects'] else what
        return inside(lab, rom, what, 'python3', '/src/tools/dslab/check.py', number, str(int(a.seconds * 191.95) if song else 0))

    bad = 0
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as pool:
        for r in pool.map(check, chosen):
            print((r.stdout + r.stderr).rstrip(), flush=True)
            bad += r.returncode != 0
    print(f'{len(chosen) - bad} of {len(chosen)} the same')
    sys.exit(bad != 0)


if __name__ == '__main__':
    main()
