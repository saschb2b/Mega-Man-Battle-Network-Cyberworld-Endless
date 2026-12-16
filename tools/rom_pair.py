"""Load two player-supplied editions through the engine, reading only in memory."""
import ctypes
import os
from pathlib import Path
import subprocess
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


def load_pair(original, alternate, code, edition, check):
    """Check both orders, a bad digest, and the original's untouched bytes."""
    with tempfile.TemporaryDirectory() as work:
        lib = Path(work) / 'loader.so'
        includes = ['-I' + str(d) for d in (ROOT / 'src').iterdir() if d.is_dir()]
        core = ('rom', 'rom_file', 'inflate', 'rom_blue', 'rom_ds', 'rom_ds_music')
        subprocess.run(['cc', '-shared', '-fPIC', '-std=c11', '-D_DEFAULT_SOURCE', '-O2', *includes,
                        *('src/core/' + name + '.c' for name in core), 'src/emu/thumb_reloc.c',
                        '-x', 'c', '-', '-o', lib], cwd=ROOT, input=LOADER, text=True, check=True)
        loader = ctypes.CDLL(str(lib))
        loader.load.argtypes = [ctypes.c_char_p, ctypes.c_int]
        loader.load.restype = ctypes.c_void_p
        variant = getattr(loader, edition)
        variant.restype = ctypes.c_bool
        loader.unload.restype = None
        slot = loader.xrom_of_code(code)
        check(slot >= 0, 'unknown edition')
        bad = Path(work) / 'bad.bin'
        with bad.open('wb') as f:
            f.seek(12 if code == b'A5TE' else 0xAC)
            f.write(code)
            f.truncate(alternate.stat().st_size)
        check(not loader.load(os.fsencode(bad), slot), 'bad checksum accepted')
        views = []
        for first, second, alt in ((original, alternate, False), (alternate, original, True)):
            addr = loader.load(os.fsencode(first), slot)
            check(addr and variant() == alt, f'loading {first.name}')
            check(not loader.load(os.fsencode(second), slot), 'two editions in one slot')
            check(variant() == alt, 'second edition replaced the first')
            views.append(ctypes.string_at(addr, SIZE))
            loader.unload(slot)
        check(views[0] == original.read_bytes(), 'original changed')
        return views
