#!/usr/bin/env python3
"""ds_verify.py [SONG...|all] [--seconds N] [--jobs N]: the engine's DS sound
driver (src/audio/ds_*.c) against the one on the cartridge, song by song
(docs/rom/ds-sound.md).

For each song (hex, as --render-song names them; five by default): Double Team
DS in an emulated DS without a screen (tools/dslab, melonDS), its title's song
made this one in memory, every write to the sound registers and every sample
written down; the engine's player on the same song (tools/dslab/trace.c, built
from src/); tools/dslab/check.py between them: PASS or the first differences.

Needs the USA cartridge in the ROM folder (~/.cache/mmbn-ref/roms) and Docker;
the first run builds the image. Writes .build/ds-verify/. Exits 1 where a song
differs."""
import argparse
import concurrent.futures
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROMS = os.environ.get('CYBERWORLD_ROM_DIR', os.path.expanduser('~/.cache/mmbn-ref/roms'))
IMAGE, WORK = 'cyberworld-dslab', os.path.join(ROOT, '.build/ds-verify')
SONGS = [n for n in range(1, 42) if n != 10]     # (10 is the title's file again)
SOME = [0x01, 0x13, 0x16, 0x17, 0x1D]            # the title, the net, two that part at a wave's end, the credits (a bank of their own)
PLAYER = [f'src/audio/ds_{part}.c' for part in ('seq', 'channel', 'spu', 'song')] + ['src/core/rom_ds_songs.c', 'src/core/rom_ds_music.c']


def cartridge():
    for name in sorted(os.listdir(ROMS)):
        path = os.path.join(ROMS, name)
        if name.endswith('.nds') and os.path.getsize(path) == 0x2000000:
            with open(path, 'rb') as f:
                if f.read(16)[12:] == b'A5TE':
                    return path
    sys.exit('ds_verify: no Double Team DS (USA) in ' + ROMS)


def inside(rom, tag, *command):
    name = f"{os.environ.get('CYBERWORLD_DOCKER_NAME', 'cw-ds-verify')}-{os.getpid()}-{tag}"
    return subprocess.run(['docker', 'run', '--rm', '--network', 'none', '--name', name, '-u', f'{os.getuid()}:{os.getgid()}',
                           '-v', f'{ROOT}:/src:ro', '-v', f'{WORK}:/work', '-v', f'{rom}:/rom.nds:ro', '-w', '/work', IMAGE, *command],
                          capture_output=True, text=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('songs', nargs='*')
    ap.add_argument('--seconds', type=float, default=120)
    ap.add_argument('--jobs', type=int, default=3)
    a = ap.parse_args()
    songs = SONGS if a.songs == ['all'] else [int(s, 16) for s in a.songs] or SOME
    if set(songs) - set(SONGS):
        sys.exit('ds_verify: the songs are 01 to 29 (hex), without 0A')
    rom = cartridge()
    os.makedirs(WORK, exist_ok=True)
    if subprocess.run(['docker', 'image', 'inspect', IMAGE], capture_output=True).returncode:
        subprocess.run(['docker', 'build', '-t', IMAGE, os.path.join(ROOT, 'tools/dslab')], check=True)
    built = inside(rom, 'build', 'gcc', '-O2', '-std=c11', '-Wall', '-Wextra', *(f'-I/src/src/{d}' for d in ('audio', 'core', 'emu')),
                   '-o', 'trace', '/src/tools/dslab/trace.c', *(f'/src/{c}' for c in PLAYER), '-lm')
    if built.returncode:
        sys.exit(built.stderr)
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as pool:
        for r in pool.map(lambda n: inside(rom, f'{n:x}', 'python3', '/src/tools/dslab/check.py', str(n), str(int(a.seconds * 191.95))), songs):
            print((r.stdout + r.stderr).rstrip(), flush=True)
            bad += r.returncode != 0
    print(f'{len(songs) - bad} of {len(songs)} songs the same')
    sys.exit(bad != 0)


if __name__ == '__main__':
    main()
