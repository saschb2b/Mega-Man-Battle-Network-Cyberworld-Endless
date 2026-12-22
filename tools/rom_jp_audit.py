#!/usr/bin/env python3
"""A Japanese cartridge's view against the USA ROM, word by word, and against itself (docs/rom/japan.md, Checks).

  python3 tools/rom_jp_audit.py JAPANESE.gba USA.gba     # exit 1 on a place that nothing explains

The lockstep (rom_lockstep.py) plays the view and sees what it reaches. This reads the rest, each place by its USA address:

  left      a pointer, call or work RAM address as the cartridge has it, where the tables' own rule gives the USA build's
            word, or the place of what the USA build's word points to
  altered   a word both ROMs have alike that a rule changed, and not to the same routine or script at its other place
  by hand   a halfword of no rule: the USA build's, or what its target asks for, or listed in HAND with the reason
  code      each routine followed from the calls and pointers to it: a branch, a load or the next instruction that leaves
            its piece of the cartridge finds the same place in the view
  names     each BN6 address the engine names (tools/symbols.py) holds what it holds in the USA ROM, or is in NAMED
  same run  the tables a run is made from are the USA build's (SAME)

Reads the player's ROMs, never writes them.
"""
import argparse
import hashlib
from pathlib import Path
import sys

from rom_jp import BUS, NONE, tables, u16, u32
import symbols

USA = {'bn6': '89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6', 'bn4rs': 'a97e96a7da03abd70f7953328e511b9fa29179f1',
       'bn4bm': '5e017c803ddc768efb8010314b46bc17e9757f71'}
SPARE = "code the Japanese build has more of, in the room at the region's end, and the way there"
BUFFER = 'its own buffer, where the Japanese build shares one'
TALK = 'the L talk, which the USA build reads again at each press and the Japanese one keeps from the way in'
# USA addresses (first, last) set by hand, and why
HAND = {
    'bn6': [
        (0x0080CC, 0x008114, SPARE), (0x026E1C, 0x026E1E, SPARE), (0x09DF4C, 0x09DF4E, SPARE), (0x0C6C10, 0x0C6C12, SPARE),
        (0x0F36BC, 0x0F36BE, SPARE), (0x110E86, 0x110EA4, SPARE), (0x13E1A4, 0x13E1AA, SPARE), (0x1C8BC4, 0x1C8C9C, SPARE),
        (0x0220E4, 0x02547A, 'the pictures of chips the USA build cut'),
        (0x02A486, 0x02A486, 'a branch over code only the USA build has'),
        (0x0C5EC8, 0x0C5EC8, 'a branch over code only the USA build has'),
        (0x10CF76, 0x10CF76, 'a branch over code only the USA build has'),
        (0x03FD10, 0x03FD16, TALK), (0x040354, 0x040356, TALK),
        (0x043A0C, 0x043A0E, "the USA build's inner memory code is longer"),
        (0x07925C, 0x07925E, "the USA build's inner memory code is longer"),
        (0x1D5F9C, 0x1D5F9E, "the USA build's inner memory code is longer"),
        (0x045160, 0x045162, 'one text archive for three that are alike'),
        (0x0451F0, 0x0451F2, 'one text archive for three that are alike'),
        (0x046C7C, 0x046C7C, 'the empty shop'),
        (0x09B8E4, 0x09B8E6, BUFFER), (0x129BE8, 0x129C02, BUFFER), (0x14026A, 0x140282, BUFFER),
        (0x141626, 0x14163E, BUFFER), (0x141A90, 0x141A92, BUFFER), (0x1C8CA0, 0x1C8CA2, BUFFER),
        (0x0E18F2, 0x0E190C, "a call less than the USA build's"), (0x10A2BE, 0x10A2C0, "a call less than the USA build's"),
        (0x0F80B0, 0x0F80B0, 'read past the end of a table'),
        (0x1D74D0, 0x1D74D0, "a letter's rows"),
    ],
    'bn4rs': [
        (0x043A3E, 0x043A40, "the bracket's title and plates"), (0x043D6C, 0x043D6C, "the bracket's title and plates"),
        (0x043B08, 0x043B12, "the bracket's one title picture"), (0x74CDBA, 0x74CDE0, 'an archive its script opens at other lines'),
    ],
    'bn4bm': [
        (0x043A46, 0x043A48, "the bracket's title and plates"), (0x043D74, 0x043D74, "the bracket's title and plates"),
        (0x043B10, 0x043B1A, "the bracket's one title picture"), (0x74C84A, 0x74C870, 'an archive its script opens at other lines'),
    ],
}

# BN6's names (or their beginnings) that hold something else in the Japanese build, and why the engine may read it there
NAMED = {
    'BN6_CHAT_FONT_WIDTHS': "the letters' own widths (rom_letters)",
    'BN6_CHAT_LETTER_ROWS': "a letter's rows",
    'BN6_HAND_SIZE_SET': 'the same store before another return',
    'BN6_IWRAM_CODE_ROM': 'a base, nothing is read at it',
    'BN6_KEY_NAMES': 'text', 'BN6_TRADER_TEXT': 'text', 'BN6_VENDOR_FACE': 'text',
    'BN6_MAIL_TABLE': 'where its words stand',
    'BN6_OTENKO_SPRITE': 'the sprite of a chip the USA build cut',
    'BN6_PET_LABEL': "the PET's four labels, larger there (pet_options.c)",
    'RomLayout.': "the Japanese cartridge has a row of its own (rom.c, layouts)",
}
# BN6's tables a run is made from: first, end, a row's length, the bytes of a row that may differ
SAME = [
    (0x021DA8, 0x02644C, 0x2C, {0x18, 0x19, *range(0x24, 0x2C)}, 'chip records'),
    (0x047D70, 0x048BB0, 0xE40, set(), 'shops'),
    (0x0AC718, 0x0B05C0, 0x28, set(), 'reward rows'),
    (0x0B4340, 0x0B9A5C, 0x571C, set(), 'random battles'),
]


def signed(v, bits):
    return v - (1 << bits) if v >> (bits - 1) & 1 else v


def call(d, x):
    """The place a BL at x calls, None for no BL."""
    a, b = u16(d, x), u16(d, x + 2)
    return x + 4 + signed((a & 0x7FF) << 12 | (b & 0x7FF) << 1, 23) if 0xF000 <= a < 0xF800 <= b else None


def reach(h, x):
    """(kind, place) of what a Thumb instruction at x reads or branches to within its own code, None for the others."""
    if h >> 11 in (0b01001, 0b10100):
        return 'load', (x + 4 & ~3) + (h & 255) * 4
    if h >> 11 == 0b11100:
        return 'branch', x + 4 + signed((h & 0x7FF) << 1, 12)
    if h >> 12 == 0b1101 and (h >> 8 & 15) < 14:
        return 'branch if', x + 4 + signed((h & 255) << 1, 9)
    return None


class Audit:
    def __init__(self, cart, t, usa):
        self.cart, self.t, self.usa = cart, t, usa
        self.raw, self.view = bytes(t.lay(cart)), bytes(t.apply(cart))
        self.found, self.looked = [], {}

    def say(self, kind, at, text):
        self.found.append((at, kind, text))

    def ram(self, v):
        t = self.t
        return v - (t.ram_low if v < t.ram_edge else t.ram_high)

    def by_hand(self, at):
        return any(lo <= at <= hi for lo, hi, _ in HAND[self.t.name])

    def alike(self, ours, theirs):
        """Do two pointers, the view's and the USA ROM's, lead to the same kind of thing? Its first word, or a compressed block."""
        if theirs >> 24 not in (0x08, 0x88) or theirs & 0x800000:
            return False
        a, b = u32(self.view, ours & 0x7FFFFF), u32(self.usa, theirs & 0x7FFFFF)
        packed = [v & 255 == 0x10 and 0 < v >> 8 < 0x40000 for v in (a, b)]
        return a == b != 0 or all(packed)

    def left(self):
        raw, view, usa, t = self.raw, self.view, self.usa, self.t
        n = 0
        for _, at, size in t.in_view():
            for x in range(at, at + size - 3):
                high = raw[x + 3]
                if high not in (0x08, 0x88) and (high != 0x02 or x >= t.ptr_end):
                    continue
                n += 1
                v, want = u32(raw, x), u32(usa, x)
                if u32(view, x) != v or want == v:
                    continue
                to = self.ram(v) if high == 0x02 else t.pointer(v)
                if to not in (v, NONE) and (to == want or high != 0x02 and self.alike(to, want)):
                    self.say('left', x, f'0x{v:08X} for 0x{to:08X}')
        for x in t.call_skip:
            if raw[x:x + 4] != usa[x:x + 4] != view[x:x + 4] and call(usa, x) is not None and not self.by_hand(x):
                self.say('left', x, f'a call to 0x{call(self.cart, t.cart_of(x)):06X} on the cartridge')
        self.looked['left'] = n + len(t.call_skip)

    def altered(self):
        raw, view, usa = self.raw, self.view, self.usa
        for sites, to in ((self.calls, call), (self.pointers, lambda d, x: u32(d, x) & 0x7FFFFF), (self.t.ram, None)):
            for x in sites:
                if raw[x:x + 4] != usa[x:x + 4] or view[x:x + 4] == usa[x:x + 4]:
                    continue
                ours, theirs = (to(view, x), to(usa, x)) if to else (0, 0)
                if not to or view[ours:ours + 4] != usa[theirs:theirs + 4]:
                    self.say('altered', x, f'0x{u32(raw, x):08X} to 0x{u32(view, x):08X}')
        self.looked['altered'] = len(self.calls) + len(self.pointers) + len(self.t.ram)

    def same(self, c, x):
        """Does the instruction at x of the view reach what it reaches at c of the cartridge?"""
        was, now = reach(u16(self.cart, c), c), reach(u16(self.view, x), x)
        if not was or not now or was[0] != now[0]:
            return False
        if self.t.view_of(was[1]) == now[1]:
            return True
        v = u32(self.cart, was[1])
        return was[0] == 'load' and u32(self.view, now[1]) in (v, self.t.pointer(v), self.ram(v))

    def hand(self):
        raw, view, usa, t = self.raw, self.view, self.usa, self.t
        for x, v in t.half:
            c = t.cart_of(x)
            if v == u16(usa, x) or self.by_hand(x) or c != NONE and self.same(c, x):
                continue
            # half of a pointer or work RAM address where the rules of aligned words do not reach
            if any(u32(view, a) in (t.pointer(u32(raw, a)), self.ram(u32(raw, a))) for a in (x, x - 2)):
                continue
            self.say('by hand', x, f'{u16(raw, x):04X} to {v:04X}, the USA build has {u16(usa, x):04X}')
        self.looked['by hand'] = len(t.half)

    def code(self):
        """Follow the cartridge's code. Read against its own places, looked for in the view."""
        cart, t, view = self.cart, self.t, self.view
        entries, todo, seen, steps = set(), [], bytearray(len(cart)), []

        def enter(c):
            if 0x200 <= c < t.ptr_end and c not in entries and u16(cart, c) >> 9 == 0b1011010:
                entries.add(c)
                todo.append(c)
        for x in range(0x200, t.code_end, 4):
            w = u32(cart, x)
            if w >> 24 == 8 and w & 1:
                enter(w & 0x7FFFFE)
        for x in self.calls:
            if t.cart_of(x) != NONE:
                enter(call(cart, t.cart_of(x)))
        while todo:
            x = todo.pop()
            while 0 <= x < t.ptr_end and not seen[x]:
                h = u16(cart, x)
                seen[x] = 1
                if call(cart, x) is not None:
                    enter(call(cart, x))
                    seen[x + 2] = 1
                    steps.append(('next', x + 2, x + 4))
                    x += 4
                    continue
                to = reach(h, x)
                if to:
                    steps.append((to[0], x, to[1]))
                    if to[0] == 'branch':
                        x = to[1]
                        continue
                    if to[0] == 'branch if':
                        todo.append(to[1])
                if h >> 8 == 0xBD or h & 0xFF87 in (0x4700, 0x4687):
                    break
                steps.append(('next', x, x + 2))
                x += 2
        for kind, c, to in steps:
            x, want = t.view_of(c), t.view_of(to)
            if x == NONE or self.by_hand(x):
                continue
            if kind == 'next':
                ok = x + to - c == want or self.by_hand(x + to - c)
            else:
                ok = self.same(c, x)
            if not ok:
                self.say('code', x, f'{kind} on the cartridge 0x{c:06X} to 0x{to:06X}')
        self.looked['code'] = len(steps)
        self.entries = len(entries)

    def names(self):
        syms = [s for s in symbols.build(symbols.GAMES[0], [])[1].values()
                if isinstance(s.get('address'), int) and BUS <= s['address'] < BUS + len(self.usa)]
        aimed = {b for sites in (self.calls, self.pointers, self.t.ram) for x in sites for b in range(x, x + 4)}
        for s in syms:
            at = (s['address'] & ~1) - BUS
            here, there = self.view[at:at + 4], self.usa[at:at + 4]
            packed = here[0] == there[0] == 0x10 and here[3] == there[3] == 0
            if any(here[i] != there[i] and at + i not in aimed for i in range(4)) and not packed \
                    and not s['name'].startswith(tuple(NAMED)):
                self.say('names', at, f"{s['name']}: {here.hex(' ')}, the USA build has {there.hex(' ')}")
        self.looked['names'] = len(syms)

    def same_run(self):
        for first, end, row, free, what in SAME:
            for x in range(first, end):
                if self.view[x] != self.usa[x] and (x - first) % row not in free:
                    self.say('same run', x, f'{what}: {self.view[x]:02X}, the USA build has {self.usa[x]:02X}')
        self.looked['same run'] = sum(end - first for first, end, _, _, _ in SAME)

    def run(self):
        t = self.t
        self.calls = {x for x, _ in t.call_sites(self.raw)} - set(t.call_skip)
        self.pointers = {x for x, _ in t.pointer_sites(self.raw)} - set(t.ptr_skip) | set(t.ptr_odd)
        self.left()
        self.altered()
        self.hand()
        if t.name == 'bn6':     # (BN4 is never run, tools/bn4_blue.py compares what is read of it)
            self.code()
            self.names()
            self.same_run()
        return self.found


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('japanese')
    a.add_argument('usa')
    o = a.parse_args()
    cart, t = tables(o.japanese)
    usa = Path(o.usa).read_bytes()
    if hashlib.sha1(usa).hexdigest() != USA[t.name]:
        raise SystemExit(f"{o.usa}: not {t.name}'s USA ROM")
    audit = Audit(cart, t, usa)
    found = audit.run()
    for at, kind, text in sorted(found):
        print(f'0x{at:06X} {kind}: {text}')
    print(f'{t.name}: ' + ', '.join(f'{k} {v}' for k, v in audit.looked.items()) + f' looked at, {len(found)} unexplained')
    return 1 if found else 0


if __name__ == '__main__':
    sys.exit(main())
