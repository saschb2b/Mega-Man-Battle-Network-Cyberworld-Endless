#!/usr/bin/env python3
"""The tables that lay a Japanese cartridge out at the USA build's addresses (docs/rom/japan.md).

  python3 tools/rom_jp.py check ROM.gba...       # each cartridge through the engine's own code: its view against the pinned SHA-1
  python3 tools/rom_jp.py view ROM.gba OUT.bin   # write that view out, for a disassembler or the lockstep (.build/ only)
  python3 tools/rom_jp.py where ROM.gba ADDRESS...            # a USA address's place on the cartridge, and -c the other way
  python3 tools/rom_jp.py fix ROM.gba [--pointer AT] [--word AT=VALUE] [--half AT=VALUE] [--leave AT]

AT is a USA address (the view's). fix adds a pointer the tables missed, sets a word or a halfword, or leaves one a rule
changed as the cartridge has it, then writes the tables again and prints the new pin. Reads the player's ROM, never writes it.
"""
import argparse
import ctypes
import hashlib
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SIZE = 8 << 20
BUS = 0x08000000
# the game code in the header: the tables' prefix and file
EDITIONS = {'BR5J': 'bn6', 'B4WJ': 'bn4rs', 'B4BJ': 'bn4bm'}
NONE = 0xFFFFFFFF


def u16(d, x):
    return d[x] | d[x + 1] << 8


def u32(d, x):
    return struct.unpack_from('<I', d, x)[0]


def put(d, x, v, n):
    d[x:x + n] = v.to_bytes(n, 'little')


def deltas(sites):
    """Ascending places as steps of a byte, 255 for 255 and more to come."""
    out, at = [], 0
    for x in sites:
        d = x - at
        while d >= 255:
            out.append(255)
            d -= 255
        out.append(d)
        at = x
    return out


def places(steps):
    out, at, part = [], 0, 0
    for s in steps:
        part += s
        if s != 255:
            at += part
            part = 0
            out.append(at)
    return out


class Tables:
    """One cartridge's: rom_jp.c's RomJp, in the same words."""

    def __init__(self, name):
        self.name = name
        self.about = self.pin = ''
        self.parts = []          # cartridge, view, size: the first `mapped` of them the whole cartridge once, by its places
        self.mapped = 0
        self.code_end = self.ptr_end = self.ram_edge = self.ram_low = self.ram_high = 0
        self.call_skip, self.ptr_skip, self.ptr_odd, self.ram = [], [], [], []
        self.half = []

    @property
    def path(self):
        return ROOT / f'src/core/rom_jp_{self.name}.inc'

    # ---- the file ----

    def read(self):
        s = self.path.read_text()
        self.about = re.match(r'/\* (.*?) \*/', s, re.S).group(1)

        def body(key):
            return re.search(rf'\b{self.name}_{key}\[[^=]*=\s*\{{(.*?)\n\}};', s, re.S).group(1)

        def numbers(text):
            return [int(x, 0) for x in re.findall(r'0x[0-9A-Fa-f]+|\d+', text)]
        flat = numbers(body('part'))
        self.parts = [tuple(flat[i:i + 3]) for i in range(0, len(flat), 3)]
        flat = numbers(body('half'))
        self.half = [tuple(flat[i:i + 2]) for i in range(0, len(flat), 2)]
        self.call_skip = numbers(body('call_skip'))
        self.ptr_skip, self.ptr_odd, self.ram = (places(numbers(body(k))) for k in ('ptr_skip', 'ptr_odd', 'ram'))
        row = re.search(rf'RomJp rom_jp_{self.name} = \{{(.*?)\n\}};', s, re.S).group(1)
        for key in ('mapped', 'code_end', 'ptr_end', 'ram_edge', 'ram_low', 'ram_high'):
            setattr(self, key, int(re.search(rf'\.{key} = (\w+)', row).group(1), 0))
        self.pin = re.search(r'view: ([0-9a-f]{40})', s).group(1)
        return self

    def write(self):
        def lines(items, width=150):
            out, line = [], '\t'
            for i in items:
                if len(line) + len(i) + 2 > width:
                    out.append(line.rstrip())
                    line = '\t'
                line += i + ', '
            out.append(line.rstrip())
            return '\n'.join(out)
        n = self.name
        rows = lambda t: lines('{' + ','.join(f'0x{x:X}' for x in r) + '}' for r in t)
        steps = lambda t: lines((str(x) for x in deltas(t)))
        self.path.write_text(f'''/* {self.about} */
/* view: {self.pin} (its SHA-1, tools/rom_jp.py check) */
/* the cartridge's place, the USA build's, the length */
static const uint32_t {n}_part[][3] = {{
{rows(self.parts)}
}};
/* halfwords that only look like a call */
static const uint32_t {n}_call_skip[] = {{
{lines(f'0x{x:X}' for x in self.call_skip or [NONE])}
}};
/* aligned words that only look like a pointer (steps from one to the next, 255 and more to come) */
static const uint8_t {n}_ptr_skip[] = {{
{steps(self.ptr_skip)}
}};
/* pointers inside scripts, at any byte */
static const uint8_t {n}_ptr_odd[] = {{
{steps(self.ptr_odd)}
}};
/* work RAM addresses that move by their area's step */
static const uint8_t {n}_ram[] = {{
{steps(self.ram)}
}};
/* branches, loads and work RAM addresses aimed one by one */
static const uint32_t {n}_half[][2] = {{
{rows(self.half)}
}};
const RomJp rom_jp_{n} = {{
	.part = {n}_part, .parts = ROWS({n}_part), .mapped = {self.mapped}, .code_end = 0x{self.code_end:X}, .ptr_end = 0x{self.ptr_end:X},
	.call_skip = {n}_call_skip, .call_skips = ROWS({n}_call_skip),
	.ptr_skip = {n}_ptr_skip, .ptr_skips = sizeof {n}_ptr_skip, .ptr_odd = {n}_ptr_odd, .ptr_odds = sizeof {n}_ptr_odd,
	.ram = {n}_ram, .rams = sizeof {n}_ram, .ram_edge = 0x{self.ram_edge:X}, .ram_low = 0x{self.ram_low:X}, .ram_high = 0x{self.ram_high:X},
	.half = {n}_half, .halves = ROWS({n}_half),
}};
''')

    # ---- the rules, as rom_jp.c has them ----

    def view_of(self, at):
        lo, hi = 0, self.mapped
        while lo < hi:
            mid = (lo + hi) // 2
            if self.parts[mid][0] <= at:
                lo = mid + 1
            else:
                hi = mid
        if not lo:
            return NONE
        cart, view, size = self.parts[lo - 1]
        return view + at - cart if at < cart + size else NONE

    def cart_of(self, at):
        for cart, view, size in self.parts:
            if view <= at < view + size:
                return cart + at - view
        return NONE

    def pointer(self, v):
        """What a word becomes as a pointer, NONE for no pointer."""
        t = v & 0x7FFFFF
        if v >> 24 not in (0x08, 0x88) or v & 0x800000 or t < 0x100:
            return NONE
        to = self.view_of(t)
        if to == NONE and t & 1 and self.view_of(t - 1) != NONE:
            to = self.view_of(t - 1) + 1
        return NONE if to == NONE else (v & 0xFF800000) | to

    def in_view(self):
        return sorted(self.parts, key=lambda p: p[1])

    def lay(self, cart):
        """The pieces in their places, nothing aimed yet."""
        out = bytearray(SIZE)
        for c, v, n in self.parts:
            out[v:v + n] = cart[c:c + n]
        return out

    def call_sites(self, raw):
        """(place, target, the call's new halves) of every pair of halfwords that reads as a call"""
        for c, v, n in self.in_view():
            if c >= self.code_end:
                continue
            i = c & 1
            while i + 4 <= n:
                a, b = u16(raw, v + i), u16(raw, v + i + 2)
                if 0xF000 <= a < 0xF800 <= b:
                    d = (a & 0x7FF) << 12 | (b & 0x7FF) << 1
                    t = self.view_of((c + i + 4 + (d - 0x800000 if d & 0x400000 else d)) & 0xFFFFFFFF)
                    if t != NONE:
                        d = t - (v + i + 4)
                        yield v + i, (0xF000 | d >> 12 & 0x7FF) | (0xF800 | d >> 1 & 0x7FF) << 16
                    i += 2
                i += 2

    def pointer_sites(self, raw):
        """(place, the pointer's new value) of every aligned word that reads as one and would change"""
        for c, v, n in self.in_view():
            if v >= self.ptr_end:
                continue
            for x in range((v + 3) & ~3, v + n - 3, 4):
                new = self.pointer(u32(raw, x))
                if new not in (NONE, u32(raw, x)):
                    yield x, new

    def apply(self, cart):
        out = self.lay(cart)
        skip = set(self.call_skip)
        for x, v in list(self.call_sites(out)):
            if x not in skip:
                put(out, x, v, 4)
        skip = set(self.ptr_skip)
        for x, v in list(self.pointer_sites(out)):
            if x not in skip:
                put(out, x, v, 4)
        for x in self.ptr_odd:
            put(out, x, self.pointer(u32(out, x)), 4)
        for x in self.ram:
            v = u32(out, x)
            put(out, x, v - (self.ram_low if v < self.ram_edge else self.ram_high), 4)
        for x, v in self.half:
            put(out, x, v, 2)
        return out

    # ---- made from a finished view ----

    def encode(self, cart, view, odd, ram):
        """The lists that turn `cart`, laid out by self.parts, into `view`. odd: where a script's pointers stand; ram: where a
        work RAM address moves by the rule. What no list explains goes into the halfwords."""
        self.call_skip, self.ptr_skip, self.ptr_odd, self.ram, self.half = [], [], [], [], []
        raw = self.lay(cart)
        self.call_skip = [x for x, v in self.call_sites(raw) if u32(view, x) != v and u32(raw, x) != v]
        self.ptr_end, end = 0, self.ptr_end      # (the calls alone)
        laid = self.apply(cart)
        self.ptr_end = end
        self.ptr_skip = [x for x, v in self.pointer_sites(laid) if u32(view, x) != v]
        self.ptr_odd = [x for x in sorted(odd) if x & 3 and self.pointer(u32(raw, x)) == u32(view, x) != u32(raw, x)]
        self.ram = [x for x in sorted(ram)
                    if u32(raw, x) - (self.ram_low if u32(raw, x) < self.ram_edge else self.ram_high) == u32(view, x)]
        got = self.apply(cart)
        self.half = [(x, u16(view, x)) for x in range(0, SIZE, 2) if got[x:x + 2] != view[x:x + 2]]
        assert self.apply(cart) == view
        self.pin = hashlib.sha1(view).hexdigest()


def tables(rom):
    d = Path(rom).read_bytes()
    code = d[0xAC:0xB0].decode('ascii', 'replace')
    if len(d) != SIZE or code not in EDITIONS:
        raise SystemExit(f'{rom}: no Japanese cartridge of these tables (code {code})')
    return d, Tables(EDITIONS[code]).read()


def engine_view(cart, name):
    """The view as the game makes it: rom_jp.c built and called."""
    with tempfile.TemporaryDirectory() as work:
        lib = Path(work) / 'jp.so'
        main = f'#include "rom_jp.h"\nint make(uint8_t *d) {{ return rom_jp_prepare(d, &rom_jp_{name}); }}\n'
        includes = ['-I' + str(d) for d in (ROOT / 'src').iterdir() if d.is_dir()]
        subprocess.run(['cc', '-shared', '-fPIC', '-std=c11', '-O2', *includes, 'src/core/rom_jp.c', 'src/emu/thumb_reloc.c',
                        '-x', 'c', '-', '-o', lib], cwd=ROOT, input=main, text=True, check=True)
        data = ctypes.create_string_buffer(cart, SIZE)
        if not ctypes.CDLL(str(lib)).make(data):
            raise SystemExit('rom_jp_prepare failed')
        return bytearray(data.raw)


def check(roms):
    ok = True
    for rom in roms:
        cart, t = tables(rom)
        for how, view in (('tool', t.apply(cart)), ('engine', engine_view(cart, t.name))):
            pin = hashlib.sha1(view).hexdigest()
            ok &= pin == t.pin
            print(f'{t.name} {how}: {pin} {"ok" if pin == t.pin else "not the pinned " + t.pin}')
    return ok


def fix(rom, pointers, words, halves, leave):
    cart, t = tables(rom)
    view, raw = t.apply(cart), t.lay(cart)
    odd, ram = set(t.ptr_odd), set(t.ram)
    for x in pointers:
        v = t.pointer(u32(raw, x))
        if v == NONE:
            raise SystemExit(f'0x{x:06X} holds no pointer (0x{u32(raw, x):08X})')
        put(view, x, v, 4)
        odd |= {x} if x & 3 else set()
    for x in leave:
        view[x:x + 4] = raw[x:x + 4]
    for at, n in ((words, 4), (halves, 2)):
        for x, v in at:
            put(view, x, v, n)
    t.encode(cart, view, odd, ram)
    t.write()
    print(t.name, t.pin)


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('do', choices=('check', 'view', 'where', 'fix'))
    a.add_argument('args', nargs='+')
    a.add_argument('-c', '--cartridge', action='store_true')
    number = lambda s: int(s, 0) & 0x7FFFFFFF & ~BUS
    pair = lambda s: (number(s.split('=')[0]), int(s.split('=')[1], 0))
    a.add_argument('--pointer', type=number, action='append', default=[])
    a.add_argument('--leave', type=number, action='append', default=[])
    a.add_argument('--word', type=pair, action='append', default=[])
    a.add_argument('--half', type=pair, action='append', default=[])
    o = a.parse_args()
    if o.do == 'check':
        return 0 if check(o.args) else 1
    if o.do == 'view':
        cart, t = tables(o.args[0])
        Path(o.args[1]).write_bytes(engine_view(cart, t.name))
    elif o.do == 'where':
        t = tables(o.args[0])[1]
        for x in o.args[1:]:
            to = (t.view_of if o.cartridge else t.cart_of)(number(x))
            print(x, 'nowhere' if to == NONE else f'0x{to:06X}')
    else:
        fix(o.args[0], o.pointer, o.word, o.half, o.leave)
    return 0


if __name__ == '__main__':
    sys.exit(main())
