"""Home Away from Home. 45 bars on the house clock, including 12 slower
bars at the pond. A glimpse of the partner's wave, then the path from
the boardwalk to that battle. A wordless glimpse after the end card.
See docs/releases/overview.md for the players' side.
"""
import os
import sys

from PIL import Image, ImageDraw, ImageOps

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import trailer as kit
import trailer_online as online
from trailers import PREVIEWS, house as h
from trailers import v0_29_0_music as music
from trailers import v0_29_0_footage as runs
from trailers.house import Narration, Segment, Shot, Tile

VERSION = '0.29.0'
NAME = 'HOME AWAY FROM HOME'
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
    im = h.net(fr)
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
    ('hp-walk', 0, 2.5, "WELCOME BACK TO LAN'S HP"),
    ('den-fetch', 0, 2.25, 'ANYONE UP FOR FETCH?'),
    ('den-team', 20, 1.36, 'CHOOSE A PARTNER AND A CODE'),
    ('den-power', 12, 1.82, 'CALL IN YOUR NEW METTAUR V2'),
    ('seal', 111, 1, 'ONE WAY OUT. ONE GUARDIAN.'),
]


def segments():
    return [
        Segment("LAN'S HP", [
            Shot('SKY GARDEN', 'TWO STAIRS. ONE BRIDGE.', [(0, 'hp-walk', 154, 2.32)]),
            Shot('THE DEN PAD', 'A SHORT HOP TO THE VIRUS DEN', [(0, 'hp-pad', 5, 1.3), (2, 'hp-pad', 66, 1)]),
            Shot('THE MEADOW', 'THE WOODS PART AS YOUR DEN GROWS', [(0, 'den-full', 101, 1.45)]),
        ]),
        Segment('THE VIRUS DEN', [
            Shot('THE FAMILIES', 'FAMILIES IN THE VIRUS DEN', [(0, 'den-cards', 0, 1)], count='27', bars=2),
            Shot('JUKEBOX', 'FIND A SONG. FIND ITS BIGGEST FAN.', [(0, 'den-song', 14, 1), (2, 'den-dance', 104, 1.6)]),
            Shot('PLAY TIME', 'FIVE FRIENDS. FIVE DIFFERENT GAMES.', [
                (0, 'den-dig', 233, 1.35), (1.67, 'den-rally', 109, 1.42), (3.33, 'den-manor', 93, 1.6),
                (5, 'den-castle', 188, 1.55), (6.5, 'den-school', 177, 1.4)], bars=2),
        ]),
        Segment('VIRUS PETS', [
            Shot('THE VP CHIP', 'PUT YOUR PARTNER IN YOUR FOLDER', [(0, 'vp-folder', 4, 1), (2.5, 'den-hand', 52, 1)]),
            Shot('GROW', 'CARE, SPARE CHIPS AND A KNOCKOUT', [(0, 'den-evolve', 138, 1.8)]),
            Shot('EVOLUTION', 'EVOLVE YOUR FRIENDS ACROSS RUNS', evolutions(), bars=3),
        ]),
        Segment('BACK ON THE NET', [
            Shot('NET SQUARE', 'FOLLOW THE LIGHTS TO THE ARENA', [(0, 'promenade-lan', 102, 1.6), (2.5, 'promenade-lan', 211, 1.4)]),
            Shot('SEASIDE', 'WIND ALONG THE NEW BOARDWALKS', [(0, 'boardwalk', 27, 1.2)]),
            Shot('CROSSTALK', 'THREE SIGNALS. WHICH ONE DO YOU CUT?', [(0, 'signals', 2, 1.12)]),
            Shot('TWO RELAYS', 'TRACE BOTH SIGNALS ON WI-FI', [(0, 'signals', 127, 1.94)]),
            Shot('GLITCH', 'OTHER AREAS TEAR THROUGH THE FLOOR', [(0, 'fracture', 23, 1.5), (2, 'fracture', 145, 1.8)]),
        ]),
        Segment('THE GUARDIANS', [
            Shot('THE ENTRANCE', 'BASS SWEEPS IN. DUO DROPS FROM ABOVE.', [(0, 'bass-cloak', 32, 1), (2, 'duo-gold', 30, 1)]),
            Shot('THE RETURN', 'NEBULA GREY AND GREGAR RISE', [(0, 'grey-rise', 33, 1), (2, 'beast-roar', 51, 1)]),
            Shot('GREGAR', 'THREE ROWS OF FIRE', [(0, 'beast-fire', 89, 1)]),
            Shot('THE LAST HIT', 'HEATMAN GOES UP IN SPARKS', [(0, 'burst', 19, 1)]),
            Shot('THE WAY OUT', 'GUARDIAN DATA OPENS THE BARRIER', [(0, 'unlock', 12, 1), (2, 'unlock', 168, 1)]),
        ]),
    ]


GAMES = {'den-dig': ('METTAUR', 'GEM DIG'), 'den-rally': ('GUNNER', 'POND RALLY'),
         'den-manor': ('HAUNTED CANDLE', 'MANOR LIGHTS'), 'den-castle': ('SWORDY', 'CASTLE CUT'),
         'den-school': ('PIRANHA', 'SCHOOL CALL')}
FORMS = {'den-gunner': ('GUNNER', 352), 'den-swordy': ('SWORDY', 352), 'den-evolve': ('METTAUR', 304)}


def evolutions():
    # One uninterrupted ritual per bar. Match the white flash, then
    # leave the name and the new form in view for the last beat.
    return [(0, 'den-gunner', 286, 2.85), (4, 'den-swordy', 286, 2.85),
            (8, 'den-evolve', 238, 2.85)]


class HomeTrailer(h.Trailer):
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
        frame, _ = self.big_frame(fr)
        frame = Image.blend(dark, frame, 0.4)
        rise = min(1, max(0, (k - music.RIFT_TEAR) / 18))
        if rise:
            right = (h.W // 2, 0, h.W, h.H)
            edge = frame.crop(right)
            violet = ImageOps.colorize(edge.convert('L'), 'black', (217, 101, 255), whitepoint=128)
            frame.paste(Image.blend(edge, violet, rise), right)
        frame.paste(h.big('rift-arena', i), h.BIG)
        return Image.blend(dark, frame, min(1, (i + 1) / 7))

    def panel_words(self, d, seg, shot, fr, dx):
        super().panel_words(d, seg, shot, fr, dx)
        if not shot:
            return
        # The bottom two rows are free in the Den. Keep the game and
        # resident names there so the action never needs a lower third.
        if shot.tag == 'THE FAMILIES':
            page = (fr - shot.start) // 32
            detail = ('BTLRCARD', f'{9 * (page + 1):02d} / 27')
        elif shot.tag in ('PLAY TIME', 'EVOLUTION'):
            scene, sample = shot.sample(fr, self.beat)
            if shot.tag == 'PLAY TIME':
                detail = GAMES[scene]
            else:
                name, reveal = FORMS[scene]
                detail = (name, 'V2' if sample >= reveal else 'V1')
        else:
            return
        for i, words in enumerate(detail):
            h.text(d, (240, 464 + i * 44), words, 25 + i * 5, h.CYAN_TEXT if not i else h.GOLD,
                   True, 'mm', shade=h.GAUGE_IN, width=350)

    def arrive(self, small, old, new, fr, shot, seg):
        # A cut out of nine full frames cannot wipe from one unrelated
        # card. Give the first transformation its entire opening too.
        if shot.tag in ('JUKEBOX', 'EVOLUTION'):
            small.paste(new, h.PIC)
        else:
            super().arrive(small, old, new, fr, shot, seg)

    def draw_segment(self, fr):
        seg, shot = self.where(fr)
        im = super().draw_segment(fr)
        x, y = (v * h.S for v in h.PIC)
        if shot is None:
            scene, start, rate, words = OPENERS[int(seg.number) - 1]
            frame = h.pic(scene, start + int((fr - seg.card) * rate))
            im.paste(frame.resize((720, 480), Image.NEAREST), (x, y))
            self.caption(ImageDraw.Draw(im), words)
        elif shot.tag == 'THE FAMILIES':
            # Three pages of nine. Each entire card is on screen for two
            # garden beats. Keep identical buttons and text registered.
            page = (fr - shot.start) // 32
            for i in range(9):
                first = runs.home.FAMILY_SAMPLES[9 * page + i]
                im.paste(h.pic('den-cards', first), (x + i % 3 * 240, y + i // 3 * 160))
        return im


T = HomeTrailer(
    version=VERSION, name=NAME, music=music, accent=ACCENT, field=field, cut=ripple,
    status='PREVIEW' if VERSION in PREVIEWS else 'OUT NOW',
    cold=[(0, 'fracture', 98, 1.96), (4, 'den-call', 327, 1.14)],
    hello=HELLO, thanks=THANKS, segments=segments(),
    recap=[Tile('hp-files', 276, ('CHIP ARCHIVE', 'SEND A BATCH')),
           Tile('den-rare', 26, ('RARE FIND', 'NEW NEIGHBOUR'), rate=1.5),
           Tile('snow-tracks', 6, ('DECEMBER', 'FOOTPRINTS'), rate=1),
           Tile('living-room', 65, ("LAN'S TV", 'NT WARRIOR'), rate=1)],
    recap_caption=('WHAT WILL YOU BRING HOME?', ''))

PLAY_LABEL, POSTER = T.play_label, T.poster


def scenes():
    return T.scenes(runs.SCENES)


def online_scenes():
    return {'promenade': runs.promenade()}


def footage(keep):
    online.capture(kit.WORK, online_scenes(), keep)
    runs.rift(kit.WORK, keep)


def compose(only=None):
    T.compose(only)
