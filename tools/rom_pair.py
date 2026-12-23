"""Load two player-supplied editions through the engine, reading only in memory."""
from contextlib import contextmanager
import ctypes
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SIZE = 8 << 20
LOADER = '''
#include "rom.h"
#include <stdlib.h>

const void *load(const char *path, int slot) {
    return xrom_load(path) ? XR[slot].data : NULL;
}

void unload(int id) {
    XRom *slot = &XR[id];
    free(slot->data);
    *slot = (XRom){0};
}
'''


def build_probe(program, source):
    """Compile a local read-only registry probe, stripping unused engine dependencies.
    It includes rom.c, whose rows point at the editions' tables in two more files."""
    includes = ['-I' + str(d) for d in (ROOT / 'src').iterdir() if d.is_dir()]
    strip = '-Wl,-dead_strip' if sys.platform == 'darwin' else '-Wl,--gc-sections'
    subprocess.run(['cc', '-std=c11', '-D_DEFAULT_SOURCE', '-O1', '-ffunction-sections',
                    '-fdata-sections', strip, *includes, 'src/core/rom_jp.c', 'src/core/rom_ds.c', '-x', 'c', '-', '-o', program],
                   input=source, text=True, cwd=ROOT, check=True)


@contextmanager
def engine_loader(rom, code, check):
    """Build the same reader for either slot and reject an empty image with a real header."""
    with tempfile.TemporaryDirectory() as work:
        lib = Path(work) / 'loader.so'
        includes = ['-I' + str(d) for d in (ROOT / 'src').iterdir() if d.is_dir()]
        core = ('rom', 'rom_text', 'rom_file', 'inflate', 'rom_blue', 'rom_jp', 'rom_ds', 'rom_ds_music', 'rom_ds_songs')
        subprocess.run(['cc', '-shared', '-fPIC', '-std=c11', '-D_DEFAULT_SOURCE', '-O2', *includes,
                        *('src/core/' + name + '.c' for name in core), 'src/emu/thumb_reloc.c',
                        '-x', 'c', '-', '-o', lib], cwd=ROOT, input=LOADER, text=True, check=True)
        loader = ctypes.CDLL(str(lib))
        loader.load.argtypes = [ctypes.c_char_p, ctypes.c_int]
        loader.load.restype = ctypes.c_void_p
        loader.unload.restype = None
        slot = loader.xrom_of_code(code)
        check(slot >= 0, 'unknown edition')
        bad = Path(work) / 'bad.bin'
        with bad.open('wb') as f:
            f.seek(12 if code.startswith(b'A5T') else 0xAC)
            f.write(code)
            f.truncate(rom.stat().st_size)
        check(not loader.load(os.fsencode(bad), slot), 'bad checksum accepted')
        yield loader, slot


def load_ds(rom, reference, check, code=b'A5TE'):
    """Only the DS game may fill this slot. The GBA reference stays on the test side."""
    with engine_loader(rom, code, check) as (loader, slot):
        for code in (b'BRKE', b'BRBE'):
            check(loader.xrom_of_code(code) < 0, 'GBA edition offered')
        check(not loader.load(os.fsencode(reference), slot), 'GBA reference accepted')
        addr = loader.load(os.fsencode(rom), slot)
        check(addr, 'DS not loaded')
        check(not loader.load(os.fsencode(rom), slot), 'DS loaded twice')
        view = ctypes.string_at(addr, SIZE)
        loader.unload(slot)
        return view


def load_pair(original, alternate, code, edition, check, told=True):
    """Check both orders, a bad digest, and the original's untouched bytes. `edition` is
    the engine's test for the alternate; `told` False where it holds of neither."""
    with engine_loader(alternate, code, check) as (loader, slot):
        variant = getattr(loader, edition)
        variant.restype = ctypes.c_bool
        views = []
        for first, second, alt in ((original, alternate, False), (alternate, original, told)):
            addr = loader.load(os.fsencode(first), slot)
            check(addr and variant() == alt, f'loading {first.name}')
            check(not loader.load(os.fsencode(second), slot), 'two editions in one slot')
            check(variant() == alt, 'second edition replaced the first')
            views.append(ctypes.string_at(addr, SIZE))
            loader.unload(slot)
        check(views[0] == original.read_bytes(), 'original changed')
        return views
