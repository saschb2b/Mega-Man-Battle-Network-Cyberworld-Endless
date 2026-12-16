"""Home Away from Home. 45 bars on the house clock, including 12 slower
bars at the pond. A glimpse of the partner's wave, then the path from
the boardwalk to that battle. A wordless glimpse after the end card.
See docs/releases/overview.md for the players' side.
"""
from functools import lru_cache
import os
import sys

from PIL import Image, ImageDraw, ImageOps

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import trailer as kit
import trailer_online as online
from trailers import PREVIEWS, house as h, pet
from trailers import v0_29_0_music as music
from trailers import v0_29_0_footage as runs
from trailers.house import Narration, Segment, Shot, Tile

VERSION = '0.29.0'
NAME = 'Home Away from Home'
ACCENT = (255, 115, 156)  # the VP heart
BN6_ONLY = runs.BN6_ONLY
YOUTUBE_HOOK = 'Raise a Virus Pet'
THUMBNAILS = [
    dict(hero=('den-evolve', 348), region=(15, 22, 160), words=('VIRUS', 'PETS!'), lit=1),
    dict(hero=('grey-rise', 57), region=(0, 8, 240), words=('GUARDIANS', 'AWAKEN!'), lit=1, side='right'),
    dict(hero=('den-dig', 54), region=(0, 12, 240), words=('5 DEN', 'GAMES'), lit=0, side='right'),
]


def field(fr):
    """The pond on the net. Ripples run out from the boardwalk lights,
    three-quarter speed in the garden. Each pair meets at a grid point."""
    # After the credits only the old battle grid comes back.
    im = h.net(fr) if fr >= music.BARS * 48 else pet.field(fr)
    d = ImageDraw.Draw(im)
    start, end = music.START * 48, music.RETURN * 48
    tick = fr - max(0, min(fr, end) - start) // 4
    for x, y, colour in ((31, 78, ACCENT), (385, 154, h.FRAME_HI), (158, 238, ACCENT), (269, 2, h.FRAME_HI)):
        for phase in (0, 48, 96):
            r = (tick // 2 + phase) % 144
            ink = h.lerp(h.NET, colour, 0.47 * (1 - r / 144))
            d.line([(x - r, y), (x, y - r // 2), (x + r, y), (x, y + r // 2), (x - r, y)], fill=ink)
        d.rectangle((x - 1, y - 1, x + 1, y + 1), fill=colour)
    return im


def ripple(small, old, new, t):
    """An isometric wave through the play window, with a bright lip."""
    if old is None or t >= 1:
        small.paste(new, h.PIC)
        return
    radius = round(280 * t)
    mask = Image.new('L', new.size)
    d = ImageDraw.Draw(mask)
    d.polygon([(120 - radius, 80), (120, 80 - radius // 2), (120 + radius, 80),
               (120, 80 + radius // 2)], fill=255)
    frame = Image.composite(new, old, mask)
    d = ImageDraw.Draw(frame)
    for r, colour in ((radius, h.FRAME_HI), (radius - 3, h.WHITE)):
        d.line([(120 - r, 80), (120, 80 - r // 2), (120 + r, 80), (120, 80 + r // 2), (120 - r, 80)], fill=colour)
    small.paste(frame, h.PIC)


HELLO = Narration('dad-hello', [(0, "Hi,everyone! It's Lan's dad."),
                                (5, 'Cyberworld Endless is a new Net on every dive.'),
                                (11, "Now,here's what 0.29.0 brings!")],
                  backdrop=[(0, 'green-run', 88, 1), (5, 'boardwalk', 18, 1), (7, 'weather-run', 45, 1),
                            (9, 'grey-rise', 30, 1.4), (11, 'beast-roar', 52, 1),
                            (12.5, 'den-rare', 8, 1.9), (14, 'den-rare', 43, 1.4)])
THANKS = Narration('dad-thanks', [(0, "And that's 0.29.0!"), (4, 'Thanks for diving in,everyone!'),
                                  (8, 'Take care of each other,OK?')],
                   backdrop=[(0, 'beast-fire', 86, 1), (4, 'hp-walk', 16, 1), (8, 'den-fetch', 10, 1.4)])

# The chapter cards play a scene of their own. Keep the chapter heading
# on the plate and the shot list in the same position throughout.
OPENERS = [
    ('hp-walk', 0, 2.5, "Welcome back to Lan's HP"),
    ('den-fetch', 0, 2.25, 'Anyone up for fetch?'),
    ('den-team', 20, 1.36, 'Choose a partner and a code'),
    ('den-power', 12, 1.82, 'Call in your new Mettaur V2'),
    ('seal', 111, 1, 'One way out. One guardian.'),
]


def segments():
    return [
        Segment("Lan's HP", [
            Shot('Sky garden', 'Two stairs. One bridge.', [(0, 'hp-walk', 154, 2.32)]),
            Shot('The Den pad', 'A short hop to the Virus Den', [(0, 'hp-pad', 5, 1.3), (2, 'hp-pad', 66, 1)]),
            Shot('The meadow', 'The woods part as your Den grows', [(0, 'den-full', 101, 1.45)]),
        ], icon='icon-layers'),
        Segment('The Virus Den', [
            Shot('The families', 'families in the Virus Den', [(0, 'den-cards', 0, 1)], count='27', bars=2),
            Shot('Jukebox', 'Find a song. Find its biggest fan.', [(0, 'den-song', 14, 1), (2, 'den-dance', 104, 1.6)]),
            Shot('Play time', 'Five friends. Five different games.', [
                (0, 'den-dig', 233, 1.35), (1.67, 'den-rally', 109, 1.42), (3.33, 'den-manor', 93, 1.6),
                (5, 'den-castle', 188, 1.55), (6.5, 'den-school', 177, 1.4)], bars=2),
        ], icon='icon-bug'),
        Segment('Virus Pets', [
            Shot('The VP chip', 'Put your partner in your Folder', [(0, 'vp-folder', 4, 1), (2.5, 'den-hand', 52, 1)]),
            Shot('Grow', 'Care, spare chips and a knockout', [(0, 'den-evolve', 138, 1.8)]),
            Shot('Evolution', 'Evolve your friends across runs', evolutions(), bars=3),
        ], icon='icon-chip'),
        Segment('Back on the Net', [
            Shot('Net Square', 'Follow the lights to the Arena', [(0, 'promenade-lan', 102, 1.6), (2.5, 'promenade-lan', 211, 1.4)]),
            Shot('Seaside', 'Wind along the new boardwalks', [(0, 'boardwalk', 27, 1.2)]),
            Shot('Crosstalk', 'Three signals. Which one do you cut?', [(0, 'signals', 2, 1.12)]),
            Shot('Two relays', 'Trace both signals on Wi-Fi', [(0, 'signals', 127, 1.94)]),
            Shot('Glitch', 'Other areas tear through the floor', [(0, 'fracture', 23, 1.5), (2, 'fracture', 145, 1.8)]),
        ], icon='icon-server'),
        Segment('The Guardians', [
            Shot('The entrance', 'Bass sweeps in. Duo drops from above.', [(0, 'bass-cloak', 32, 1), (2, 'duo-gold', 30, 1)]),
            Shot('The return', 'Nebula Grey and Gregar rise', [(0, 'grey-rise', 33, 1), (2, 'beast-roar', 51, 1)]),
            Shot('Gregar', 'Three rows of fire', [(0, 'beast-fire', 89, 1)]),
            Shot('The last hit', 'HeatMan goes up in sparks', [(0, 'burst', 19, 1)]),
            Shot('The way out', 'Guardian data opens the barrier', [(0, 'unlock', 12, 1), (2, 'unlock', 168, 1)]),
        ], icon='icon-star'),
    ]


GAMES = {'den-dig': ('Mettaur', 'Gem Dig'), 'den-rally': ('Gunner', 'Pond Rally'),
         'den-manor': ('Haunted Candle', 'Manor Lights'), 'den-castle': ('Swordy', 'Castle Cut'),
         'den-school': ('Piranha', 'School Call')}
FORMS = {'den-gunner': ('Gunner', 352), 'den-swordy': ('Swordy', 352), 'den-evolve': ('Mettaur', 304)}


def evolutions():
    # One uninterrupted ritual per bar. Match the white flash, then
    # leave the name and the new form in view for the last beat.
    return [(0, 'den-gunner', 286, 2.85), (4, 'den-swordy', 286, 2.85),
            (8, 'den-evolve', 238, 2.85)]


@lru_cache(None)
def heart():
    """The VP light on the partner's chip."""
    rows = (
        '  ###   ###  ',
        ' #+++###+++# ',
        '#+WW+++++ooo#',
        '#+W+ooooooov#',
        '#++oooooooov#',
        '#ooooooooovv#',
        ' #ooooooovv# ',
        '  #ooooovv#  ',
        '   #ooovv#   ',
        '    #ovv#    ',
        '     #v#     ',
        '      #      ',
    )
    ink = {'#': pet.INK, 'W': h.WHITE, '+': (255, 192, 212), 'o': ACCENT, 'v': (210, 45, 99)}
    im = Image.new('RGBA', (len(rows[0]), len(rows)))
    for y, row in enumerate(rows):
        for x, ch in enumerate(row):
            if ch in ink:
                im.putpixel((x, y), ink[ch])
    return pet.enlarge(im, 3)


class HomeTrailer(pet.Trailer):
    def chapter_icon(self, seg):
        icon = super().chapter_icon(seg)
        if seg.icon == 'icon-chip':
            icon = icon.copy()
            pet.place(icon, heart(), 42, 32)
        return icon

    def draw_end(self, fr):
        # Give the card its full three bars before the signal drops.
        k = fr - self.slots['end'][1]
        if k < 0:
            return super().draw_end(fr)
        dark = Image.new('RGB', (h.W, h.H))
        if k < 6:
            return Image.blend(super().draw_end(fr), dark, (k + 1) / 6)
        if k < music.RIFT_IN or k >= music.RIFT_OUT:
            return dark

        # Keep the PET window dim. The far edge catches the violet
        # light of the split. The entire game frame stays untouched.
        i = k - music.RIFT_IN
        frame, _ = h.Trailer.big_frame(self, fr)
        frame = Image.blend(dark, frame, 0.4)
        rise = min(1, max(0, (k - music.RIFT_TEAR) / 18))
        if rise:
            right = (h.W // 2, 0, h.W, h.H)
            edge = frame.crop(right)
            violet = ImageOps.colorize(edge.convert('L'), 'black', (217, 101, 255), whitepoint=128)
            frame.paste(Image.blend(edge, violet, rise), right)
        frame.paste(h.big('rift-arena', i), h.BIG)
        return Image.blend(dark, frame, min(1, (i + 1) / 7))

    def detail(self, d, shot, fr):
        if shot.tag == 'The families':
            page = (fr - shot.start) // 32
            detail = ('BtlrCard', f'{9 * (page + 1):02d} / 27')
        elif shot.tag in ('Play time', 'Evolution'):
            scene, sample = shot.sample(fr, self.beat)
            if shot.tag == 'Play time':
                detail = GAMES[scene]
            else:
                name, reveal = FORMS[scene]
                detail = (name, 'V2' if sample >= reveal else 'V1')
        else:
            return
        pet.line(d, 251, 505, detail[0], 32, pet.ICE, 600, 'mm')
        pet.line(d, 251, 549, detail[1], 40, pet.GOLD, 700, 'mm')

    def arrive(self, small, old, new, fr, shot, seg):
        # A cut out of nine full frames cannot wipe from one unrelated
        # card. Give the first transformation its entire opening too.
        if shot.tag in ('Jukebox', 'Evolution'):
            small.paste(new, h.PIC)
        else:
            super().arrive(small, old, new, fr, shot, seg)

    def opener(self, seg, fr):
        scene, start, rate, words = OPENERS[int(seg.number) - 1]
        frame = h.pic(scene, start + int((fr - seg.card) * rate))
        return pet.enlarge(frame, 3), words

    def picture(self, seg, shot, fr):
        if shot.tag != 'The families':
            return super().picture(seg, shot, fr)
        # Three pages of nine. Each entire card is on screen for two
        # garden beats. Keep identical buttons and text registered.
        page = (fr - shot.start) // 32
        grid = Image.new('RGB', (720, 480))
        for i in range(9):
            first = runs.home.FAMILY_SAMPLES[9 * page + i]
            grid.paste(h.pic('den-cards', first), (i % 3 * 240, i // 3 * 160))
        return grid


T = HomeTrailer(
    version=VERSION, name=NAME, music=music, accent=ACCENT, field=field, cut=ripple,
    status='PREVIEW' if VERSION in PREVIEWS else 'OUT NOW',
    cold=[(0, 'fracture', 98, 1.96), (4, 'den-call', 327, 1.14)],
    hello=HELLO, thanks=THANKS, segments=segments(),
    recap=[Tile('hp-files', 276, ('Chip Archive', 'Send a batch')),
           Tile('den-rare', 26, ('Rare find', 'New neighbour'), rate=1.5),
           Tile('snow-tracks', 6, ('December', 'Footprints'), rate=1),
           Tile('living-room', 65, ("Lan's TV", 'NT Warrior'), rate=1)],
    recap_caption=('What will you bring home?', ''))

PLAY_LABEL, POSTER = f'Watch the {VERSION} trailer', T.poster
PLAY_POSTER = T.play_poster


def scenes():
    return T.scenes(runs.SCENES)


def online_scenes():
    return {'promenade': runs.promenade()}


def footage(keep):
    online.capture(kit.WORK, online_scenes(), keep)
    runs.rift(kit.WORK, keep)


def compose(only=None):
    T.compose(only)
