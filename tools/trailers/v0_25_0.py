"""0.25.0's trailer, CHOOSE YOUR WAY: the third cut on the blueprint
(.claude/skills/trailer/blueprint.md), the house look (house.py: 0.17.0's
frame) with what is this release's own.

The owner's direction (30 November 2026): the headline is the decision
paths, then everything else since the last version; and of the music,
"try this time not to let the highs peak so much. I love the other parts
though" (v0_25_0_music.py).

Its own: the accent, the ROUTE screen's gold (what a way costs is written
there in gold: a release about weighing a price); the field, the battle's
net with the ROUTE screen's own map drifting over it, a line that forks
into three ways and meets again, a light running one of them; the cut,
the old shot parting in the middle over the new one, as the ROUTE screen
parts over the warp once a way is taken (`part`); the tune
(v0_25_0_music.py).

The release, read from the pull requests merged since 0.24.0 (0.24.1 and
0.24.2 were fixes and the site's wiki), the climax last:
01 THE ROUTE SCREEN (issue 922; PRs 976, 990, 991): every way on, on the
   pad you take anyway; a row a way with what it holds and, in gold, what
   it costs; a risked layer (the Undernet's, a dark one, the Glitch
   layer) in place of the act's second, its shop and heal given up; a
   guardian never met a signal; a light running the route taken.
02 THE TOURNAMENT (PRs 985, 989, 994): a rare event on a ring of its own
   on an act's first layer, BN4's hologram projector on it, its bracket,
   three Navis in a row with no heal between, and a bigger one after each
   one won. BN4's ROM beside BN6's.
03 SET UP YOUR RUN: a seed of your own (PR 979), Breaker, the eleventh
   starting folder (PR 1002), the chip archive in Lan's HP (PR 983), the
   sparring HeelNavi (PR 981).
04 ONE FORM A RUN (issue 774; PR 1008 took the gate off): the setup's
   FORM row, CROSS, SOUL BN5 or SOUL BN4; BN4's twelve Souls in BN6's
   engine (0.24.0's cut left them and the row out: no player reached
   them then); every guardian paying in the run's form.
The recap: Run without holding B (PR 978), Lan's HP in one row (PR 996),
a dark layer's board with BN5's drips (PR 1004), NetBattles a frame
sooner (PRs 1005, 1007).

Its footage: v0_25_0_footage.py's scripted runs, whole frames of the game
from the developer's ROMs. A scene not taken yet draws as a card marked
FOOTAGE TO COME.

    python3 build.py host && python3 tools/trailer.py 0.25.0 [--keep] [--frames A,B]
"""
import os
import sys

from PIL import ImageDraw

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from trailers import house  # noqa: E402
from trailers import v0_25_0_music as music  # noqa: E402
from trailers.house import Narration, Segment, Shot, Tile  # noqa: E402

try:
    from trailers import v0_25_0_footage as runs  # noqa: E402
except ImportError:                       # (before the runs are written: every shot a stand-in)
    runs = None

VERSION = '0.25.0'
NAME = 'CHOOSE YOUR WAY'
BN6_ONLY = tuple(getattr(runs, 'BN6_ONLY', ()))
ACCENT = house.GOLD
# the map's lines, dim on the navy: the ways in the screen's cyan, the light and the stops in its gold
WAY = house.lerp(house.FRAME, house.NET, 0.66)
STOP = house.lerp(house.GOLD, house.NET, 0.55)
SPAN = 264                                 # one fork and its meeting again, in the field's pixels
ROWS = (66, 120, 174)                      # the three ways' heights


def _way(x0, row):
    """one way of a fork: out of the line, along its row, back into the line"""
    y = ROWS[row]
    return [(x0, 120), (x0 + 36, 120), (x0 + 66, y), (x0 + 198, y), (x0 + 228, 120), (x0 + SPAN, 120)]


def _along(points, t):
    """the point a share t along a line of points"""
    lengths = [abs(bx - ax) + abs(by - ay) for (ax, ay), (bx, by) in zip(points, points[1:])]
    left = t * sum(lengths)
    for ((ax, ay), (bx, by)), n in zip(zip(points, points[1:]), lengths):
        if left <= n:
            return round(ax + (bx - ax) * left / n), round(ay + (by - ay) * left / n)
        left -= n
    return points[-1]


def field(fr):
    """the battle's net, the ROUTE screen's map drifting left over it: a
    line forking into three ways and meeting again, a stop on each, a
    light running the way taken, another way each time"""
    im = house.net(fr)
    d = ImageDraw.Draw(im)
    drift = fr // 3
    for k in range(-1, 3):
        n = k + drift // SPAN              # this fork's number along the whole line
        x0 = k * SPAN - drift % SPAN
        for row in range(3):
            d.line(_way(x0, row), fill=WAY)
            x = x0 + 132
            d.rectangle([x - 3, ROWS[row] - 3, x + 3, ROWS[row] + 3], outline=STOP, fill=house.NET)
        d.rectangle([x0 - 2, 118, x0 + 2, 122], fill=WAY)
        t = (fr % 144) / 144
        for back in range(5):
            x, y = _along(_way(x0, (n * 7 + fr // 144) % 3), max(0.0, t - back * 0.012))
            d.point((x, y), fill=house.lerp(house.GOLD, house.NET, 0.25 + back * 0.15))
    return im


def part(small, old, new, t):
    """the cut: the old shot parting in the middle, its halves going up
    and down off the new one, as the ROUTE screen parts over the warp"""
    x, y = house.PIC
    small.paste(new, house.PIC)
    if t >= 1 or old is None:
        return
    dy = round(80 * t)
    if dy < 80:
        small.paste(old.crop((0, dy, 240, 80)), (x, y))
        small.paste(old.crop((0, 80, 240, 160 - dy)), (x, y + 80 + dy))
    d = ImageDraw.Draw(small)
    d.line([(x, y + 80 - dy), (x + 239, y + 80 - dy)], fill=house.WHITE)
    d.line([(x, y + 79 + dy), (x + 239, y + 79 + dy)], fill=house.WHITE)


def hello_backdrop():
    """behind Dad's hello: a dive under way; a new Net on every dive
    (three areas); the hand-over, a beat of each segment's best shot"""
    return [(0, 'dive-walk', 0, 1),
            (5, 'area-a', 0, 1), (7, 'area-b', 0, 1), (9, 'area-c', 0, 1),
            (11, 'route-take', 188, 1), (12.5, 'tourney-round', 275, 1), (14, 'form-soul4-a', 210, 1)]


def thanks_backdrop():
    """behind his thanks: the release's battles again, then MegaMan on
    his way"""
    return [(0, 'battle-a', 165, 1), (4, 'form-soul5-a', 150, 1), (8, 'onward', 0, 1)]


HELLO = Narration('dad-hello', [(0, "Hi,everyone! It's Lan's dad."),
                                (5, 'Cyberworld Endless is a new Net on every dive.'),
                                (11, "Now,here's what 0.25.0 brings!")], backdrop=hello_backdrop())
THANKS = Narration('dad-thanks', [(0, "And that's 0.25.0!"),
                                  (4, 'Thanks for diving in,everyone!'),
                                  (8, 'Choose your way with care,OK?')], backdrop=thanks_backdrop())


# (the samples: v0_25_0_footage.py's MARKS, marked by eye; a shot is 48 of them. The ROUTE screen's reads cut at
# three lines (fixed before the tag) are left out: route-home's SciLab read, route-teases' sealed row not shown)
def segments():
    return [
        Segment('THE ROUTE SCREEN', [
            # (onto act 2's exit pad: the screen opens, Oran Area 2 against the Undernet's layer)
            Shot('THE PAD', 'ONE PAD. EVERY WAY ON, ON ONE SCREEN', [(0, 'route-pad', 20, 1)]),
            # (the rows, what each holds and its cost in gold; the cursor down to the Undernet's)
            Shot('THE PRICE', 'EACH WAY: WHAT IT HOLDS, WHAT IT COSTS', [(0, 'route-pad', 100, 1)]),
            # (a dark layer's row, "It's gone dark!")
            Shot('THE RISK', 'A RISKED LAYER COSTS THE SHOP AND HEAL', [(0, 'route-rows', 95, 1)]),
            # (Lan's HP's ways into the next act, "And a strong Navi's signal...")
            Shot('SIGNALS', "A GUARDIAN YOU NEVER MET? HIS SIGNAL", [(0, 'route-home', 120, 1)]),
            # (A on the Undernet's row: it blinks, the light runs the route, the screen parts)
            Shot('TAKE IT', 'TAKE IT: A LIGHT RUNS YOUR ROUTE', [(0, 'route-take', 180, 1)]),
        ], icon='icon-layers'),
        Segment('THE TOURNAMENT', [
            # (MegaMan walks up to the ring, the hologram over BN4's projector; the Mr.Prog's question)
            Shot('THE RING', 'A RARE RING OFF THE WAY, ONE TRY', [(0, 'tourney-ring', 110, 1), (2, 'tourney-ask', 338, 1)]),
            # (BN4's Den Battle Tournament bracket, from the projector)
            Shot('THE BRACKET', "BN4'S BRACKET ON ITS OWN PROJECTOR", [(0, 'tourney-bracket', 120, 1)]),
            # (round 1: WideSwrd and Sword against BurnerMan's flames)
            Shot('3 IN A ROW', 'THREE NAVIS IN A ROW, NO HEAL BETWEEN', [(0, 'tourney-round', 255, 1)], count='3'),
            # (the champion's bracket; then "THIS IS THE RED SUN TOURNAMENT!")
            Shot('IT GROWS', 'WIN IT, AND THE NEXT ONE IS BIGGER', [(0, 'tourney-champion', 556, 1), (2, 'tourney-grown', 196, 1)]),
        ], icon='icon-star'),
        Segment('SET UP YOUR RUN', [
            # (the Seed row's digits turning, 25C0FFEE kept)
            Shot('A SEED', 'TYPE A SEED: THE SAME NET FOR A RACE', [(0, 'setup-seed', 358, 1)]),
            # (the shelf on Breaker; Geddon cracking every empty panel)
            Shot('BREAKER', 'BREAKER, THE ELEVENTH STARTING FOLDER', [(0, 'setup-breaker', 45, 1), (1.5, 'breaker-battle', 1004, 1)]),
            # (Cannon A sent: 1 OF 4 CODES! 3 TO GO!)
            Shot('THE ARCHIVE', "SPARE CHIPS GO TO DAD'S LAB, FOR GOOD", [(0, 'archive', 560, 1)]),
            # (the HeelNavi's Virus Battler screen; a round won)
            Shot('PRACTICE', 'SPAR THE VIRUS BATTLER, NOTHING STAKED', [(0, 'spar', 180, 1), (2, 'spar', 1222, 1)]),
        ], icon='icon-code'),
        Segment('ONE FORM A RUN', [
            # (the FORM row: CROSS, then SOUL BN5 and SOUL BN4)
            Shot('YOUR FORM', 'CROSS, SOUL BN5 OR SOUL BN4: YOUR PICK', [(0, 'setup-form', 20, 1), (2, 'setup-form', 100, 1)]),
            # (SlashCross taken in the dark; Beast Out's flare)
            Shot('CROSS', "CROSS: BN6'S CROSSES AND BEAST OUT", [(0, 'form-cross', 160, 1), (2, 'form-beast', 184, 1)]),
            # (KnightSoul's and ShadowSoul's flash)
            Shot('SOUL BN5', "SOUL BN5: BOTH TEAMS' TWELVE SOULS", [(0, 'form-soul5-a', 140, 1), (2, 'form-soul5-b', 140, 1)], count='12'),
            # (FireSoul's flash and MegaMan united; WindSoul's charged wind)
            Shot('SOUL BN4', "SOUL BN4: ITS TWELVE, IN BN6'S ENGINE", [(0, 'form-soul4-a', 204, 1), (2, 'form-soul4-b', 410, 1)], count='12'),
            # (HeatMan deleted in a SOUL BN4 run: MegaMan got: FireSoul!!)
            Shot('PAID IN KIND', 'EVERY GUARDIAN PAYS IN YOUR FORM', [(0, 'form-reward', 742, 1)]),
        ], icon='icon-swap'),
    ]


ENTRIES = house.changelog(VERSION)[0]
T = house.Trailer(
    version=VERSION, name=NAME, music=music, accent=ACCENT, field=field, cut=part,
    # (a way taken: the row blinks, the light runs the route, the screen parts; then FireSoul's flash, MegaMan united)
    cold=[(0, 'route-take', 182, 1), (4, 'form-soul4-a', 206, 1)],
    hello=HELLO, thanks=THANKS, segments=segments(),
    recap=[Tile('run-always', 152, ('RUN WITHOUT', 'HOLDING B')),
           Tile('lanhp-row', 44, ("LAN'S HP,", 'TIDIED UP')),
           Tile('board-drips', 12, ("A DARK LAYER'S BOARD", "HANGS BN5'S DRIPS")),
           Tile('netbattle', 26, ('NETBATTLES ANSWER', 'A FRAME SOONER'))],
    recap_caption=('ALL THAT CHANGED IN 0.25.0:', str(ENTRIES)))

PLAY_LABEL = T.play_label
POSTER = T.poster

# YouTube (docs/project/youtube.md): the title's hook, and the thumbnails
# for Studio's Test & compare (tools/trailer_thumbnail.py), a region of a
# whole frame each with two or three words
YOUTUBE_HOOK = 'Choose Your Way'
THUMBNAILS = [
    # (the ROUTE screen as the light runs the route taken; the champion's bracket; MegaMan united with FireSoul)
    {'hero': ('route-take', 196), 'region': (0, 20, 240), 'words': ('CHOOSE', 'YOUR WAY!'), 'lit': 1, 'side': 'right'},
    {'hero': ('tourney-champion', 560), 'region': (0, 20, 240), 'words': ('WIN THE', 'TOURNEY!'), 'lit': 1, 'side': 'right'},
    {'hero': ('form-soul4-a', 244), 'region': (0, 25, 240), 'words': ('BN4', 'SOULS!'), 'lit': 1, 'side': 'right'},
]


def scenes():
    return T.scenes(dict(getattr(runs, 'SCENES', {})))


def compose(only=None):
    T.compose(only)
