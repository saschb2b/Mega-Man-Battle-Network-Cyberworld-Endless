"""The trailers, one for each release that earned one (AGENTS.md,
Trailers): a VERSION's footage and look in vX_Y_Z.py, its music in
vX_Y_Z_music.py. CURRENT is the one shown: docs/clips/trailer.* are its,
and the 3DS HOME Menu banner plays its music's BANNER. Any other renders
from here into .build/ only: an older one, whose video stays at its
release's tag, and the next release's while it is being made, which
becomes CURRENT once the owner has seen it (the trailer skill, step 6)."""
import importlib

CURRENT = '0.30.0'
VERSIONS = ('0.3.0', '0.12.0', '0.13.0', '0.14.0', '0.15.0', '0.16.0', '0.17.0', '0.19.0', '0.20.0', '0.21.0', '0.22.0', '0.24.0', '0.25.0', '0.27.0', '0.29.0', '0.30.0')
# Only selectable by version. The default YouTube export still has a
# published master for every entry in VERSIONS during trailer review.
PREVIEWS = ()


def module(version=None, music=False):
    """A trailer's module, the current one's by default: its look, or with
    `music` its music (which needs nothing outside the standard library,
    for the 3DS build's banner)."""
    version = version or CURRENT
    if version not in VERSIONS + PREVIEWS:
        raise SystemExit(f'no trailer {version}: {", ".join(VERSIONS + PREVIEWS)}')
    return importlib.import_module('trailers.v' + version.replace('.', '_') + ('_music' if music else ''))


def music(version=None):
    return module(version, music=True)
