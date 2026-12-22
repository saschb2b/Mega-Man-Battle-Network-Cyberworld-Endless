"""The cartridges' ROM offsets in src/core/rom.c, as text, for the tools that
read one without a build. The editions of BN5 and BN4 share theirs in macros:
DOUBLE_TEAM, RED_SUN and BLUE_MOON, the last two with BN4_SHARED."""
import os
import re

SOURCE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'src', 'core', 'rom.c')


def macro(text, name):
    """A macro's body and where it stands in the text, its line joins blank
    (so an offset into the body is one into the file); None for no macro."""
    m = re.search(r'^#define ' + re.escape(name) + r' ((?:.*\\\n)*.*)', text, re.M)
    return (m.group(1).replace('\\\n', ' \n'), m.start(1)) if m else None


def offset(name, field):
    """A ROM offset of a cartridge: offset('RED_SUN', 'sprite_lists')."""
    with open(SOURCE) as f:
        body, _ = macro(f.read(), name)
    return int(re.search(r'\.' + field + r'\s*=\s*(0x[0-9A-Fa-f]+)', body).group(1), 16)


def bn4(rom):
    """The macro of a BN4 cartridge's own tables, by its header."""
    return 'BLUE_MOON' if rom[0xAE:0xAF] == b'B' else 'RED_SUN'
