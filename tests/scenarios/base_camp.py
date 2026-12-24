"""Dr. Hikari's base camp (docs/game/base-camp.md), its scenes met as a
player meets them: before the first dive, on the way home, after a deletion
and at the short net's end, each told once a profile (the short net's end
after every win), START through any of them, and none lost to a quit. A
typed seed's run hears none of it, nor does the week's dive
(online_week.py)."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from home_jackin import ARRIVED, JACK_IN  # noqa: E402
from home_mom import CALLED, JACK_OUT, STAIRS, asks  # noqa: E402
from home_town import OUT, talk  # noqa: E402
from home_pet import CONTINUE  # noqa: E402
from keynote import NOTHING_SAID, RINGS  # noqa: E402
from netcafe import CLUB_INVITE, HOME as CAFE  # noqa: E402
from new_game_reaches_the_net import STEPS as NEW_GAME  # noqa: E402

# (story=99: a headless run told the story as one of the title's is;
# storytold=: the scenes told before, a bit each by enum CampScene)
NEEDS = ('bn4', 'bn5')
ROOM = 'CYBERWORLD_STATE_POS=1 --scene town --seed 2 --dev story=99'
OPENING, FIRST_HOME, LATE, LAST_NIGHT, FELL, ENDING, TWO_SIGNALS = range(1, 8)
FOR_GUTS, WINDOW, DUST = 11, 16, 17
PROMISED, ASKED = 29, 30   # (no scenes: what Lan promised the other MegaMan, and MegaMan's question about it)
GIFT, PATCHED, THANKED, FILED = range(4)   # (storynoted=, a bit each by enum CampNote)
FREE = ('until', 'held=none', 900)


def told(*scenes):
    return sum(1 << s for s in scenes)


def paged(cond, times=300):   # (the opening's lab alone is two minutes with every line left at once)
    return ('repeat', 'press A; wait 24', cond, times)


def home(depth, *before, setup='short'):
    """An act's last layer, its guardian deleted by the autopilot, and the way home."""
    return (f'CYBERWORLD_AUTOPILOT=1 CYBERWORLD_STATE_POS=1 --scene emu --seed 3 --run-depth {depth} --guardian 1 --setup {setup} '
            f'--dev onehit,quiet,story=99,storytold={told(*before)}')


def in_the_hp(acts, *before):
    """MegaMan just home in Lan's HP after so many acts of a short net, nobody playing for him."""
    return f'CYBERWORLD_STATE_POS=1 --scene home --run-depth {3 * acts + 1} --seed 3 --setup short --dev story=99,storytold={told(*before)}'


def heard(scene):
    """His words as he comes home, and the scene after them, paged."""
    return [('repeat', 'mash A 60', f'camp={scene}', 20), paged('camp=0'), ('until', "place=Lan's HP", 900), FREE]


def nest(*before):
    """The short net's last layer: its guardian deleted by the weak autopilot, and his pad."""
    return f'CYBERWORLD_AUTOPILOT=weak --scene emu --seed 3 --run-depth 10 --setup short --dev quiet,story=99,storytold={told(*before)}'


def visit(scene, depth, *before, setup='short', through=(), leaves=0, guards):
    """The scene of a homecoming: once, and MegaMan left where he came home. `through`: what is seen on the way,
    `leaves`: another scene told with it."""
    return dict(GUARDS=guards + ', told once, and MegaMan is in the HP after it as he came home.', NEEDS=NEEDS,
                START=home(depth, *before, setup=setup), STEPS=[
        ('until', 'exitpad=open', 9000),
        ('until', 'where=town', 3000),
        ('until', f'camp={scene}', 1500),
        ('expect', 'campplace=lab'),
        ('expect', 'campback=no'),
        ('expect', f'storynow={scene}'),
        *through,
        paged('camp=0'),
        ('expect', f'storytold={1 << scene | leaves:x}'),
        ('expect', 'storynow=0'),
        ('until', 'where=town', 900),
        ('until', "place=Lan's HP", 900),
    ])


WON = [
    ('until', 'exitpad=open', 9000),
    ('until', f'camp={ENDING}', 3000),
]
# the first telling, to the title: the run's card in it, its best running on, the shot, the fall
THE_END = [
    ('expect', 'campback=no'),
    ('expect', 'campplace=lab'),
    paged('campcard=up'),
    ('repeat', 'press A; wait 40', 'campcard=runs-on', 12),
    ('until', 'campcard=none', 300),
    ('expect', 'camp=6'),
    paged('campshot=aims'),
    ('expect', 'campplace=nest'),
    ('until', 'campshot=falls', 300),
    ('until', 'title=arrives', 600),
    ('until', 'title=start', 300),
    ('expect', 'scene=title'),
    ('expect', 'cursor=new'),
    ('expect', 'marks=080'),
]
TO_LAN = [('repeat', 'press START; wait 60', 'camp=0', 4), ('until', "place=Lan's Room", 600), FREE]

# (the Mr.Prog by the first layer's arrival, his first offer, and on to the second layer)
TAKES_THE_GIFT = [
    ('do', 'wait 150'),
    ('repeat', 'press A; wait 30', 'screen=reward-pick', 40),
    ('repeat', 'wait 30', 'pickready=yes'),
    ('do', 'press A; wait 30'),
    ('repeat', 'press A; wait 30', 'chat=closed', 20),
    ('do', 'by exit'),
    ('until', 'layer=2', 600),
]

MANY = {
    'opening': dict(
        GUARDS="A profile's first dive begins in the lab and goes on in Lan's room at six, where he is up and free when it ends, no other call "
               "from Dad: told once, not again on the next start.",
        NEEDS=NEEDS, START=ROOM, STEPS=[
            ('until', f'camp={OPENING}', 600),
            ('expect', 'campplace=lab'),
            ('expect', "place=Dad's lab"),
            ('expect', 'campback=no'),
            paged('campplace=home'),
            ('expect', 'camp=1'),
            paged('camp=0'),
            FREE,
            ('expect', 'storytold=2'),
            ('expect', 'storynow=0'),
            ('expect', "place=Lan's Room"),
            ('expect', 'talk=none'),
            ('expect', 'chat=closed'),
            ('expect', 'campmorning=1'),            # (its light stays till he first comes home)
            ('do', 'hold DOWN 30; wait 10'),        # he walks
            ('expect', 'held=none'),
            ('restart', ROOM),
            ('until', 'where=town', 600),
            ('do', 'wait 120'),
            ('expect', 'camp=0'),
        ]),
    'opening-skipped': dict(
        GUARDS="START in the lab leads to Lan's room, not past it, and START there ends the scene: Lan up and free.",
        NEEDS=NEEDS, START=ROOM, STEPS=[
            ('until', f'camp={OPENING}', 600),
            ('do', 'wait 60; press START; wait 70'),
            ('expect', 'camp=1'),
            ('expect', 'campplace=home'),
            ('do', 'press START; wait 70'),
            ('expect', 'camp=0'),
            FREE,
            ('expect', 'storytold=2'),
            ('expect', "place=Lan's Room"),
            ('expect', 'chat=closed'),
        ]),
    'opening-skipped-fast': dict(
        GUARDS="START again before Lan's room is up from the black, and held on: it ends the scene and doesn't open the PET under the black. The next one does.",
        NEEDS=NEEDS, START=ROOM, STEPS=[
            ('until', f'camp={OPENING}', 600),
            ('do', 'wait 60; press START; wait 30; hold START 40; wait 60'),
            ('expect', 'camp=0'), ('expect', 'screen=town'),
            FREE,
            ('do', 'press START; wait 40'), ('expect', 'screen=pet'),
        ]),
    'opening-from-the-title': dict(
        GUARDS="NEW GAME on a fresh profile, its first setup jacked in: the lab, then Lan's room, as from any other start. SciLab's mail of its "
               "keynote is not for a first run.",
        NEEDS=NEEDS, START='CYBERWORLD_KEYNOTE=on CYBERWORLD_STATE_POS=1 --scene title --dev story=99', STEPS=[
            ('repeat', 'press START; wait 40', 'title=menu'),
            ('expect', 'cursor=new'),
            ('repeat', 'press A; wait 40', 'title=setup|title=leaving|scene=emu'),
            ('repeat', 'press START; wait 60', 'scene=emu'),
            ('until', f'camp={OPENING}', 600),
            ('expect', 'campplace=lab'),
            ('expect', 'campback=no'),
            *TO_LAN,
            ('expect', 'storytold=2'),
            *JACK_IN[:2], ('repeat', 'mash A 60', 'held=none', 20), *NOTHING_SAID,
        ]),
    'no-mail-after-a-scene': dict(
        GUARDS="A profile with runs behind it begins one with the opening, as every one from before the story does: SciLab's mail of its keynote "
               "doesn't follow it, not on the first layer either, and comes as the run is gone on with.",
        NEEDS=NEEDS, START='CYBERWORLD_KEYNOTE=on CYBERWORLD_AUTOPILOT=1 CYBERWORLD_STATE_POS=1 --scene title --dev quiet,runs=3,story=99', STEPS=[
            *NEW_GAME[:-2],
            ('until', f'camp={OPENING}', 600),
            ('until', 'where=layer', 20000),
            ('do', 'wait 200'),
            ('expect', 'keynotemail=told 0 seen 0 quiet'),
            ('restart', 'CYBERWORLD_KEYNOTE=on CYBERWORLD_STATE_POS=1 --scene title --dev quiet,story=99'),
            *CONTINUE, *RINGS,
        ]),
    'opening-to-layer-one': dict(
        GUARDS="NEW GAME by the autopilot, the opening paged to its end: from his bed Lan goes straight to his PC, jacks in, and the first layer is "
               "reached.",
        NEEDS=NEEDS, START='CYBERWORLD_AUTOPILOT=1 --scene title', STEPS=[
            *NEW_GAME[:-2],
            ('until', f'camp={OPENING}', 600),
            ('until', 'camp=0', 12000),
            ('expect', 'storytold=2'),
            ('until', 'where=layer', 6000),
            ('expect', 'layer=1'),
        ]),
    'the-morning-after': dict(
        GUARDS="The town on the opening's morning has its words of the night, the plaza's Mr.Prog's among them.",
        NEEDS=NEEDS, START=ROOM, STEPS=[
            ('until', f'camp={OPENING}', 600),
            *TO_LAN,
            ('expect', 'storycall=2'),
            ('expect', 'campmorning=1'),
            *OUT,
            *talk(60, -160),
            ('expect', 'place=Central Town'),
        ]),
    'the-morning-ends': dict(
        GUARDS="The first way home ends that morning: its light and the town's words of the night are over once Lan is back from the net.",
        NEEDS=NEEDS, START=ROOM, STEPS=[
            ('until', f'camp={OPENING}', 600),
            *TO_LAN, *JACK_IN,
            ('do', 'wait 60; hold UP+RIGHT 540'),   # (the corridor's pink pad)
            *ARRIVED,
            ('expect', 'storycall=2'),
            ('do', 'home; wait 60'),
            ('until', "place=Lan's HP", 900),
            ('repeat', 'mash A 60', f'camp={FIRST_HOME}', 20),      # (MegaMan's words as they come home)
            ('expect', 'storycall=0'),
            ('expect', 'campmorning=0'),
        ]),
    'typed-seed-silent': dict(
        GUARDS="A run on a seed of the player's own hears nothing of the story, for anyone may be racing it: Dad's own call, and Lan in his room.",
        NEEDS=NEEDS, START='CYBERWORLD_STATE_POS=1 --scene setup --dev story=99', STEPS=[
            ('until', 'title=setup', 600),
            ('do', 'wait 30; press UP; wait 10'),
            ('expect', 'row=seed'),
            ('do', 'press A; wait 6; press UP; wait 4; press A; wait 10'),
            ('repeat', 'press START; wait 60', 'scene=emu'),
            ('until', 'chat=open', 900),
            ('expect', 'camp=0'),
            ('repeat', 'mash A 60', 'chat=closed'),
            FREE,
            ('expect', 'camp=0'),
            ('expect', 'storytold=0'),
            ('expect', "place=Lan's Room"),
        ]),
    'opening-quit': dict(
        GUARDS="Quit in the opening, it is told from its start the next time.",
        NEEDS=NEEDS, START=ROOM, STEPS=[
            ('until', f'camp={OPENING}', 600),
            paged('campbeat>40', 60),
            ('restart', ROOM),
            ('until', f'camp={OPENING}', 600),
            ('expect', 'storytold=0'),
            ('expect', 'campbeat<30'),
            *TO_LAN,
            ('expect', 'storytold=2'),
        ]),
    'opening-looked-back-on': dict(
        GUARDS="A profile that has dived before the story was there looks back on that night, and is in today's room after it.",
        NEEDS=NEEDS, START='CYBERWORLD_STATE_POS=1 --scene town --seed 2', STEPS=[
            ('until', 'chat=open', 600),            # Dad's own call, as before the story
            ('repeat', 'mash A 60', 'chat=closed'),
            FREE,
            ('restart', ROOM),
            ('until', f'camp={OPENING}', 600),
            ('expect', 'campback=yes'),
            *TO_LAN[:2],
            ('until', 'chat=open', 600),            # what he says as any run of his begins
            ('repeat', 'mash A 60', 'held=none', 20),
            ('expect', 'campmorning=0'),
            ('expect', 'storytold=2'),
        ]),
    'home-after-an-act': visit(FIRST_HOME, 3, OPENING, guards="The first act won: the second area goes out"),
    'home-in-the-evening': visit(LATE, 6, OPENING, FIRST_HOME, through=[paged('campplace=home')], leaves=told(WINDOW),
                                 guards='Home in the evening: Dr. Hikari alone, his two calls, and Lan at his window'),
    'home-the-night-before-the-nest': visit(
        LAST_NIGHT, 9, OPENING, FIRST_HOME, LATE, through=[
            ('repeat', 'press A; wait 6', 'campcount=98', 400), ('repeat', 'wait 6', 'campcount=97', 12)] * 2,
        guards='The night before the Nest: the third time he asks, the number stirring each time the backup is tried'),
    'the-window-alone': dict(
        GUARDS="A profile whose evening ended at the lab, before the window was there, sees Lan at it on its next evening, once.",
        NEEDS=NEEDS, START=in_the_hp(2, OPENING, FIRST_HOME, LATE), STEPS=[
            ('repeat', 'mash A 60', f'camp={WINDOW}', 20),
            ('until', 'campplace=home', 300),
            paged('camp=0', 60),
            ('until', "place=Lan's HP", 900), FREE,
            ('expect', f'storytold={told(WINDOW):x}'),
        ]),
    'thanks-for-the-gift': dict(
        GUARDS="Lan thanks his dad for the Mr.Prog with the gift, once, as MegaMan nears the pink pad; the pad then takes him on. The Archiver, "
               "asked, has his say before his file opens, once.",
        NEEDS=NEEDS, START=in_the_hp(1, OPENING, FIRST_HOME) + f',storynoted={told(GIFT)}', STEPS=[
            ('repeat', 'mash A 60', 'held=none', 20),
            ('expect', 'storynoted=0'),              # (the state's are the profile's own)
            ('do', 'place 210 0 1; wait 20'), ('expect', 'chat=closed'),
            ('do', 'hold UP+RIGHT 45'), ('until', 'chat=open', 60),
            ('expect', f'storynoted={told(THANKED):x}'),
            ('expect', 'leaving=no'),
            paged('chat=closed', 30), FREE,
            ('do', 'place -144 84 3; wait 20; press A; wait 65'),
            ('expect', 'chat=open'), ('expect', 'screen!=archive'),
            ('expect', f'storynoted={told(THANKED, FILED):x}'),
            ('repeat', 'press A; wait 24', 'screen=archive', 20),
            ('do', 'press B; wait 30'), FREE,
            ('do', 'press A; wait 65'), ('expect', 'screen=archive'),
            ('do', 'press B; wait 30'), FREE,
            ('do', 'place 250 0 1; wait 20; hold UP+RIGHT 40'), ('until', 'leaving!=no|ways=up', 300), ('expect', 'chat=closed'),
        ]),
    'the-gift-is-noted': dict(
        GUARDS="The first layer's Mr.Prog had a gift for MegaMan: noted as he leaves that layer, for the call home, and not in a run that tells "
               "no story.",
        NEEDS=NEEDS, START='--scene emu --seed 3 --dev quiet', STEPS=TAKES_THE_GIFT + [
            ('expect', 'storynoted=0'),
            ('restart', f'--scene emu --seed 3 --dev quiet,story=99,storytold={told(OPENING)}'),
        ] + TAKES_THE_GIFT + [('expect', f'storynoted={told(GIFT):x}')]),
    'home-from-the-endless-net': visit(TWO_SIGNALS, 3, OPENING, FIRST_HOME, LATE, LAST_NIGHT, FELL, ENDING, setup='endless',
                                       guards="The endless net's first act won: two signals on the wall"),
    'something-on-the-glass': dict(
        GUARDS="Once a short net is won, the first way home with nothing else to tell has the man at the spot on the display, once; never on the "
               "night before a Nest.",
        NEEDS=NEEDS, START=in_the_hp(3, OPENING, FIRST_HOME, LATE, LAST_NIGHT, FELL, ENDING, WINDOW), STEPS=[
            ('repeat', 'mash A 60', 'held=none', 20), ('do', 'wait 200'), ('expect', 'camp=0'),
            ('restart', in_the_hp(1, OPENING, FIRST_HOME, LATE, LAST_NIGHT, FELL, ENDING, WINDOW)),
            *heard(DUST),
            ('expect', f'storytold={told(DUST):x}'),
            ('restart', in_the_hp(1, OPENING, FIRST_HOME, LATE, LAST_NIGHT, FELL, ENDING, WINDOW)),
            ('repeat', 'mash A 60', 'held=none', 20), ('do', 'wait 200'), ('expect', 'camp=0'),
        ]),
    'where-will-he-sleep': dict(
        GUARDS="On the endless net's layer 22 Lan promises the other MegaMan to come and get him: the profile keeps it, and MegaMan asks about "
               "him the first time home.",
        START=home(22, setup='endless') + ',god,hp=1000', STEPS=[
            ('until', 'exitpad=open', 9000),
            ('expect', f'storytold={told(PROMISED):x}'),
            ('until', 'where=town', 3000),
            ('until', "place=Lan's HP", 900),
            ('until', f'storytold={told(PROMISED, ASKED):x}', 1500),
            ('expect', 'chat=open'),
        ]),
    'he-calls-home': dict(
        GUARDS="The evening he rings Lan's mother up and says that both of them are fine: at home she has had the call, and asks why he did.",
        NEEDS=NEEDS, START=in_the_hp(2, OPENING, FIRST_HOME), STEPS=heard(LATE) + [
            ('expect', 'storycall=3'),
            *JACK_OUT, FREE, *STAIRS,
            ('expect', 'hour=evening'),
            ('expect', 'dad=out'),
            *asks(74, -66, 7),
            ('expect', 'momasked=1 told 0 dined 0'),
        ]),
    'he-goes-home': dict(
        GUARDS="The night before the Nest he leaves the lab for dinner: Lan's mother calls Lan down, and his father is there.",
        NEEDS=NEEDS, START=in_the_hp(3, OPENING, FIRST_HOME, LATE), STEPS=heard(LAST_NIGHT) + [
            *JACK_OUT, *CALLED,
            ('expect', 'hour=night'),
            ('expect', 'dad=home'),
            *asks(4, -80, 1),
            ('expect', 'momasked=0 told 0 dined 1'),
        ]),
    'a-friends-turn': dict(
        GUARDS="GutsMan trusts MegaMan with his plan in the cafe: why Dad needs him is told at the next homecoming, but never on the night "
               "before the Nest, when Dad is home for dinner.",
        NEEDS=NEEDS, START=CAFE, STEPS=CLUB_INVITE + [
            ('restart', in_the_hp(3, OPENING, FIRST_HOME, LATE, LAST_NIGHT)),
            ('until', "place=Lan's HP", 900),
            ('until', 'chat=open', 900),
            ('repeat', 'mash A 60', 'held=none', 20),
            ('do', 'wait 200'),
            ('expect', 'hour=night'),
            ('expect', 'camp=0'),
            ('expect', 'storytold=0'),
            ('restart', in_the_hp(2, OPENING, FIRST_HOME, LATE, LAST_NIGHT, WINDOW)),
            *heard(FOR_GUTS),
            ('expect', f'storytold={1 << FOR_GUTS:x}'),
        ]),
    'fell': dict(
        GUARDS="MegaMan's first deletion: the camp's side of it, Lan's in the middle, then the run's summary; the second one the summary alone.",
        NEEDS=NEEDS, START=f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 4 --dev fragile,story=99,storytold={told(OPENING)}', STEPS=[
            ('until', f'camp={FELL}', 14000),
            ('expect', 'campplace=lab'),
            paged('campplace=home'),                # (the other end of the line, Lan with a dark PET)
            paged('campplace=lab'),
            paged('title=summary'),
            ('expect', 'ended=deleted'),
            ('restart', f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 4 --dev fragile,story=99,storytold={told(OPENING)}'),
            ('until', f'title=summary|camp={FELL}', 14000),
            ('expect', 'title=summary'),
        ]),
    'won-twice': dict(
        GUARDS="The short net's end: the run's card in it, and the title out of its white, its first key to the setup on the net it opened. Won "
               "again it is looked back on, START through it still shows the run's card, and the title is as after any run.",
        NEEDS=NEEDS, START=nest(OPENING, FIRST_HOME, LATE, LAST_NIGHT, FELL), STEPS=[
            *WON, *THE_END,
            ('do', 'wait 30; press START; wait 60'),
            ('expect', 'title=setup'),
            ('expect', 'endless=open'),
            ('expect', 'net=endless'),
            ('repeat', 'press START; wait 60', 'scene=emu'),        # (jacked in: its news is over)
            ('restart', nest(OPENING, FIRST_HOME, LATE, LAST_NIGHT, FELL)),
            *WON,
            ('expect', 'campback=yes'),
            ('expect', 'storytold=40'),
            ('expect', 'storycount=100'),
            ('until', 'campbeat>14', 600),
            ('do', 'press START; wait 60'),
            ('expect', 'campcard=up'),
            ('repeat', 'press A; wait 40', 'title=start', 12),
            ('expect', 'runs=2'),
            ('do', 'wait 30; press START; wait 60'),
            ('expect', 'title=menu'),
            ('expect', 'cursor=new'),
        ]),
    'won-by-a-veteran': dict(
        GUARDS="A profile that has been past the endless net's first Nest before the story was there: the short net's end is told to it as well, "
               "looked back on.",
        NEEDS=NEEDS, START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 25 --setup endless --dev fragile', STEPS=[
            ('until', 'title=summary', 14000),
            ('restart', nest(OPENING)),
            *WON,
            ('expect', 'campback=yes'),
            paged('campcard=up', 160),
            ('repeat', 'press A; wait 40', 'campcard=runs-on', 12),
            paged('campshot=aims'),
            ('until', 'title=start', 1200),
        ]),
    'won-and-quit': dict(
        GUARDS="Quit in the short net's end, the run over and kept: the next one begins with it, the card left out, and goes on in Lan's room.",
        NEEDS=NEEDS, START=nest(OPENING, FIRST_HOME, LATE, LAST_NIGHT, FELL), STEPS=[
            *WON,
            ('do', 'wait 200'),
            ('expect', 'storynow=6'),
            ('restart', f'{ROOM},storytold={told(OPENING)}'),
            ('until', f'camp={ENDING}', 600),
            paged('campplace=dark', 200),
            ('expect', 'campcard=none'),
            ('repeat', 'press A; wait 24', 'camp=0', 80),
            ('until', "place=Lan's Room", 600),
            ('expect', 'storytold=40'),
            ('expect', 'storynow=0'),
        ]),
    'won-and-skipped': dict(
        GUARDS="START in the first telling leads to the run's card, then to what comes after it, then to the title, which the endless net's setup "
               "is a key away from.",
        NEEDS=NEEDS, START=nest(OPENING, FIRST_HOME, LATE, LAST_NIGHT, FELL), STEPS=[
            *WON,
            ('until', 'campbeat>14', 600),
            ('do', 'press START; wait 60'),
            ('expect', 'campcard=up'),
            ('repeat', 'press A; wait 40', 'campcard=runs-on', 12),
            ('until', 'campcard=none', 300),
            ('do', 'wait 90'),
            ('expect', 'camp=6'),
            ('do', 'press START; wait 60'),
            ('expect', 'title=start'),
            ('do', 'press START; wait 60'),
            ('expect', 'title=setup'),
            ('expect', 'net=endless'),
        ]),
}
