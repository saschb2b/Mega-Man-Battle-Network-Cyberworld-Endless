#!/usr/bin/env python3
"""chip_namesakes.py [--check]: the chips' names as numbers, src/core/xchips_names.inc, made from the three USA ROMs
(docs/rom/japan.md, Namesakes).

Which of BN5's and BN4's chips is one of BN6's is read off their names (src/core/xchips.c). A Japanese cartridge spells
its names otherwise, so the engine compares these numbers instead of the text: two chips have one number where the USA
ROMs spell their names alike in BN6's codes. The number is BN6's first chip of the name, else 1000 and BN5's first,
else 2000 and BN4's; 0 a chip without a name.

--check: exit 1 where the file is not what the ROMs give. Local only (CYBERWORLD_ROM_DIR, ~/.cache/mmbn-ref/roms)."""
import argparse
import os
import re
import sys

import library_pages as lp

OUT = os.path.join(lp.ROOT, 'src', 'core', 'xchips_names.inc')
COUNT = {'bn6': 411, 'bn5': lp.COUNT['bn5'], 'bn4': lp.COUNT['bn4']}   # (BN6's records, its Program Advances and pseudo-chips too)
FIRST = {'bn6': 0, 'bn5': 1000, 'bn4': 2000}

HEAD = '''/* The chips' names as numbers (xchips.h, xchips_name_no): one number where the USA ROMs spell two names alike. BN6's first
 * chip of the name, else 1000 and BN5's first, else 2000 and BN4's; 0 none. Written by tools/chip_namesakes.py. */
'''


def numbers(roms):
    seen, out = {}, {}
    for game in ('bn6', 'bn5', 'bn4'):
        out[game] = [0]
        for i in range(1, COUNT[game]):
            name = lp.name(roms[game], game, i)
            out[game].append(seen.setdefault(name, FIRST[game] + i) if name else 0)
    return out


def sp_marks(roms):
    """BN6's chips whose name ends in the SP mark: src/core/xchips.h's xchips_sp"""
    return [i for i in range(1, lp.COUNT['bn6']) if lp.name(roms['bn6'], 'bn6', i)[-1:] == bytes([lp.SP_MARK])]


def text(tables):
    s = HEAD
    for game, row in tables.items():
        s += f'static const uint16_t name_no{game[2]}[{len(row)}] = {{\n'
        line = '\t'
        for v in row:
            if len(line) + len(f'{v}, ') > 150:
                s, line = s + line.rstrip() + '\n', '\t'
            line += f'{v}, '
        s += line.rstrip() + '\n};\n'
    return s


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    roms = lp.roms()
    made = text(numbers(roms))
    with open(os.path.join(lp.ROOT, 'src', 'core', 'xchips.h'), encoding='utf-8') as f:
        first, last = (int(n) for n in re.findall(r'#define XCHIPS_SP_(?:FIRST|LAST) (\d+)', f.read()))
    if sp_marks(roms) != list(range(first, last + 1, 3)):
        sys.exit(f'chip_namesakes: src/core/xchips.h: xchips_sp is not the SP marks {sp_marks(roms)}')
    if a.check:
        with open(OUT, encoding='utf-8') as f:
            if f.read() != made:
                sys.exit('chip_namesakes: src/core/xchips_names.inc is not what the ROMs give (python3 tools/chip_namesakes.py)')
        print('chip_namesakes: the file is what the ROMs give')
        return
    with open(OUT, 'w', encoding='utf-8', newline='\n') as f:
        f.write(made)
    print(f'chip_namesakes: {os.path.relpath(OUT, lp.ROOT)} written')


if __name__ == '__main__':
    main()
