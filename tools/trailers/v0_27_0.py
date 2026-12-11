"""0.27.0's trailer, REAL OPERATION: the fourth cut on the blueprint
(.claude/skills/trailer/blueprint.md), the house look (house.py: 0.17.0's
frame) with what is this release's own.

Its own:
- Accent: Electric PET Cyan (house.FRAME_HI) — matching Real Operation's
  Synchro/Link Relay and the cyberworld minimap (distinct from 0.22.0 green,
  0.24.0 orange, 0.25.0 gold).
- Field: A perspective-tilted 6x3 cyber battlefield grid receding behind
  the frame, with faint cyan chip-slot pulses gliding across its panels.
- Cut: `slot_in`, a crisp top-down Battle Chip slot-in wipe with a bright
  cyan contact-pin scan line (distinct from 0.22.0 sweep, 0.24.0 ring,
  0.25.0 part).
- Tune: Sketch A ("Slot In", sketch_op_a.py) on the tamed-highs house band
  (v0_27_0_music.py).

Segments (climax last):
01 NEW 3DS, IN 3D (5 bars): perspective-tilted 6x3 battlefield at 60 fps,
   continuous 3D in dialogue/Custom/Result, clean sky & jumping foes, faster
   rendering/startup/layers.
02 CYBERWORLD MAP (5 bars): isometric PET & cyberworld minimap (Sky Area,
   Green Area raised terraces, Cybeast Nest icons, 3DS/Android second screen).
03 FRESH FINISH (4 bars): polished title screen (smooth logo lift, PRESS ANY
   KEY) and reworked two-tab Run Summary with Cause of Defeat showcase.
04 REAL OPERATION (6 bars, climax): SciLab Link Relay, autonomous MegaMan &
   stance orders, class-coded Battle Chip cartridges, Detailed/Simple HUD in
   Options, SYNCHRO DATA PA-completing rewards & Battle Lab Real-Op toggle.
Recap (2 bars): RecompLauncher, Zipped ROMs, Library tile cache (#1098),
CopyBot Comp pads & spikes / Home Bring refresh (#1096, #1097).
"""
import os
import sys

from PIL import ImageDraw

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from trailers import house  # noqa: E402
from trailers import v0_27_0_music as music  # noqa: E402
from trailers.house import Narration, Segment, Shot, Tile  # noqa: E402

try:
    from trailers import v0_27_0_footage as runs  # noqa: E402
except ImportError:
    runs = None

VERSION = '0.27.0'
NAME = 'REAL OPERATION'
BN6_ONLY = tuple(getattr(runs, 'BN6_ONLY', ()))
ACCENT = house.FRAME_HI
GRID_DIM = house.lerp(house.FRAME, house.NET, 0.72)
GRID_LIT = house.lerp(house.FRAME_HI, house.NET, 0.45)


def field(fr):
    """the battle's net with a calm perspective-tilted 6x3 cyber grid receding
    into the horizon behind the frame, and a faint cyan pulse gliding down a row"""
    im = house.net(fr)
    d = ImageDraw.Draw(im)
    cx, vy = house.LW // 2, 34
    # Horizontal perspective rows scrolling gently forward
    rows = 9
    phase = (fr % 48) / 48.0
    for i in range(rows):
        t = (i + phase) / rows
        y = round(vy + (house.LH - vy) * (t * t))
        if y <= vy + 4:
            continue
        half = round(50 + 240 * t)
        col = house.lerp(house.NET, GRID_DIM, min(1.0, t * 1.15))
        d.line([(cx - half, y), (cx + half, y)], fill=col)
    # 7 receding perspective columns (6 panels wide, matching BN6's battlefield)
    for col_i in range(-3, 4):
        x_top = cx + col_i * 18
        x_bot = cx + col_i * 92
        d.line([(x_top, vy + 10), (x_bot, house.LH)], fill=GRID_DIM)
    # Subtle gliding cyan chip-slot pulse along one receding lane
    lane = (fr // 96) % 6 - 3
    pt = (fr % 96) / 96.0
    py = round(vy + 14 + (house.LH - vy - 18) * (pt * pt))
    px = round(cx + (lane + 0.5) * (18 + 74 * pt))
    d.rectangle([px - 5, py - 1, px + 5, py + 1], fill=GRID_LIT)
    return im


def slot_in(small, old, new, t):
    """the cut: a Battle Chip slotting top-to-bottom into the game window with
    a bright cyan contact-pin edge"""
    x, y = house.PIC
    if t >= 1 or old is None:
        small.paste(new, house.PIC)
        return
    small.paste(old, house.PIC)
    h = max(1, round(160 * t))
    small.paste(new.crop((0, 0, 240, h)), (x, y))
    d = ImageDraw.Draw(small)
    ey = y + h - 1
    d.line([(x, ey), (x + 239, ey)], fill=house.FRAME_HI)
    if h >= 2:
        d.line([(x, ey - 1), (x + 239, ey - 1)], fill=house.WHITE)


def hello_backdrop():
    return [(0, 'dive-walk', 0, 1),
            (5, 'area-a', 0, 1), (7, 'area-b', 0, 1), (9, 'area-c', 0, 1),
            (11, 'stereo-battle', 0, 1), (12.5, 'map-sky', 10, 1), (14, 'realop-fight', 120, 1)]


def thanks_backdrop():
    return [(0, 'realop-fight', 220, 1), (4, 'stereo-quaker', 0, 1), (8, 'onward', 0, 1)]


HELLO = Narration('dad-hello', [(0, "Hi,everyone! It's Lan's dad."),
                                (5, 'Cyberworld Endless is a new Net on every dive.'),
                                (11, "Now,here's what 0.27.0 brings!")], backdrop=hello_backdrop())
THANKS = Narration('dad-thanks', [(0, "And that's 0.27.0!"),
                                  (4, 'Thanks for diving in,everyone!'),
                                  (8, 'Slot in and operate,OK?')], backdrop=thanks_backdrop())


def segments():
    return [
        Segment('NEW 3DS, IN 3D', [
            Shot('PERSPECTIVE', 'PERSPECTIVE 3D BATTLEFIELD AT 60 FPS', [(0, 'stereo-battle', 0, 1)], count='60 FPS'),
            Shot('CUSTOM 3D', '3D STAYS ON IN DIALOGUE AND CHIP SELECT', [(0, 'stereo-custom', 0, 1)]),
            Shot('CLEAN SKY', 'CLEAN SKY DEPTH AND JUMPING FOES IN 3D', [(0, 'stereo-quaker', 0, 1)]),
            Shot('FASTER 3DS', 'FASTER RENDERING, STARTUP AND LAYERS', [(0, 'n3ds-fast', 20, 1)]),
        ], icon='icon-3ds'),
        Segment('CYBERWORLD MAP', [
            Shot('ISOMETRIC', 'BIOME-COLOURED 3D WALKWAYS AND CURBS', [(0, 'map-sky', 4, 1)]),
            Shot('PLATFORMS', 'RAISED TERRACES, LADDERS AND LANES', [(0, 'map-green', 4, 1)]),
            Shot('ICONS & PATH', 'ANIMATED PATH AND PIXEL SERVICE ICONS', [(0, 'map-nest', 4, 1)]),
            Shot('2ND SCREEN', 'LIVE ON 3DS AND ANDROID SECOND SCREENS', [(0, 'map-second', 0, 1)]),
        ], icon='icon-layers'),
        Segment('FRESH FINISH', [
            Shot('NEW TITLE', 'SMOOTH LOGO LIFT AND PRESS ANY KEY', [(0, 'title-lift', 16, 1)]),
            Shot('DEFEAT CARD', 'RUN SUMMARY SHOWS WHAT ENDED YOUR RUN', [(0, 'summary-tabs', 10, 1)]),
            Shot('RECORDS TAB', 'LOADOUT, UNLOCKS AND TELEMETRY BY TAB', [(0, 'summary-tabs', 46, 1)]),
        ], icon='icon-star'),
        Segment('REAL OPERATION', [
            Shot('LINK RELAY', 'SCILAB LINK RELAY ON ACT 2+ LAYERS', [(0, 'relay-meet', 16, 1)]),
            Shot('LIVE ORDERS', 'MEGAMAN DODGES WHILE YOU CALL STANCES', [(0, 'realop-fight', 60, 1)]),
            Shot('CHIP DOCK', 'CLASS-CODED CHIPS: STD, MEGA AND GIGA', [(0, 'realop-fight', 220, 1)]),
            Shot('SIMPLE HUD', 'DETAILED OR SIMPLE HUD IN OPTIONS', [(0, 'realop-opts', 20, 1), (2, 'realop-simple-fight', 30, 1)]),
            Shot('SYNCHRO + LAB', 'PA-COMPLETING REWARDS AND BATTLE LAB', [(0, 'realop-synchro', 18, 1), (2, 'realop-lab', 6, 1)]),
        ], icon='icon-chip'),
    ]


ENTRIES = house.changelog(VERSION)[0]
T = house.Trailer(
    version=VERSION, name=NAME, music=music, accent=ACCENT, field=field, cut=slot_in,
    cold=[(0, 'realop-fight', 210, 1), (4, 'stereo-battle', 0, 1)],
    hello=HELLO, thanks=THANKS, segments=segments(),
    recap=[Tile('recap-recomp', 10, ('EASY SETUP ON', 'RECOMPLAUNCHER')),
           Tile('recap-zip', 4, ('ZIPPED .GBA ROMS', 'READ DIRECTLY')),
           Tile('recap-lib', 10, ('LIBRARY ART STAYS', 'DRAWN PAST 90')),
           Tile('recap-copybot', 10, ('COPYBOT TILES AND', 'HOME BRING FIXED'))],
    recap_caption=('ALL THAT CHANGED IN 0.27.0:', str(ENTRIES)))

PLAY_LABEL = T.play_label
POSTER = T.poster

YOUTUBE_HOOK = 'Real Operation'
THUMBNAILS = [
    {'hero': ('realop-fight', 90), 'region': (0, 25, 240), 'words': ('REAL OP', 'BATTLES!'), 'lit': 1, 'side': 'right'},
    {'hero': ('stereo-battle', 6), 'region': (0, 15, 240), 'words': ('3DS FIGHT', 'IN 3D!'), 'lit': 1, 'side': 'right'},
    {'hero': ('map-sky', 20), 'region': (0, 15, 240), 'words': ('NEW 3D', 'MINIMAP!'), 'lit': 1, 'side': 'right'},
]


def scenes():
    return T.scenes(dict(getattr(runs, 'SCENES', {})))


def footage(keep):
    if runs and hasattr(runs, 'footage'):
        runs.footage(keep)


def compose(only=None):
    T.compose(only)
