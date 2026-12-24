"""What stands on a Glitch layer (docs/game/unknown-caller.md, What nobody
knows). It is met, and it has said "us": they wonder about that one word,
the way in is no way for the other MegaMan, Chaud asks who is in there, and
glass comes clean. Each once, and none of it is ever answered. And its note,
which is there as long as it is."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base_camp import CAFE, CLUB_INVITE, DUST, FIRST_HOME, FOR_GUTS, FREE, LAST_NIGHT, LATE, NEEDS, OPENING, WINDOW, in_the_hp, paged, told  # noqa: E402
from both_of_them import AT_THE_LAB, HELPED, story  # noqa: E402
from extras_glitch import ARRIVE, NO, OK, WARP, WIN, WIN_AGAIN, YES  # noqa: E402

THING, US, SLEEVE, NOT_THAT, SOMEWHERE = 22, 23, 24, 25, 26   # (storynoted=, a bit each by enum CampNote)
FOR_ANOTHER = FOR_GUTS + 1


def on_it(*noted, more=''):
    """A Glitch layer in an act's second layer's place, the one before its guardian's, and what stands there spoken to."""
    return (f'--scene emu --seed 3 --run-depth 5 --dev {more}glitch,quiet,side=4,{story(OPENING)},storynoted={told(*noted)} '
            '--talk copy:800')


def its_pad(*scenes, more=''):
    """The layer before one, where the pad flickers."""
    return f'{WARP},{more}{story(*scenes)}'


def notes(*noted):
    return ('expect', f'storynoted={told(*noted):x}')


MEETS = [*ARRIVE, ('do', 'by copy; wait 20'), ('until', 'chat=open', 900)]
GOES_ON = [('do', 'by exit'), ('until', 'layer=6', 900), ('until', 'screen=map', 600)]
NO_WORD = [('do', 'wait 500'), ('expect', 'chat=closed')]
PICKS = [
    ('until', 'chat=open', 900),
    ('repeat', 'press A; wait 40', 'screen=reward-pick', 20),
    ('repeat', 'press A; wait 40', 'copy=taken', 20),
]
BY_THE_PAD = ('do', 'by exit; wait 2')

MANY = {
    'who-is-us': dict(
        GUARDS="Its words said, MegaMan has met it. Beaten, and one of its chips picked, they wonder about a word of its, once. Its "
               "note sounds as long as it is there and never after. In a first run nobody rings about it.",
        START=on_it(), STEPS=[
            *MEETS, ('until', 'lownotes>=1', 300), notes(),
            ('repeat', YES, 'copy=fighting', 30), notes(THING),
            ('until', 'turn>=1', 1200), *OK, ('do', WIN), ('repeat', WIN_AGAIN, 'doing=map', 12),
            ('expect', 'glitched=settled'), ('keep', 'lownotes'),
            *PICKS, notes(THING),
            ('until', f'storynoted={told(THING, US):x}', 900), ('expect', 'chat=open'), paged('chat=closed', 30), FREE,
            ('do', 'wait 400'), ('expect', 'chat=closed'), ('same', 'lownotes'),
            *GOES_ON, *NO_WORD, notes(THING, US), ('same', 'lownotes'),
        ]),
    'who-is-in-there': dict(
        GUARDS="Whoever has dived before is rung by Chaud on the layer after it, spoken to and left alone as it may be: once. A run that never saw it "
               "hears nothing of it.",
        START=on_it(more='veteran,').replace(',side=4', ',side=0').replace(' --talk copy:800', '').replace('--run-depth 5', '--run-depth 6'), STEPS=[
            *ARRIVE, *NO_WORD, notes(),
            ('restart', on_it(more='veteran,')), *MEETS, ('repeat', NO, 'chat=closed', 30), notes(THING),
            *GOES_ON, ('until', 'chat=open', 900), ('expect', 'echoface=normal'), paged('chat=closed', 40), FREE, notes(THING, SOMEWHERE),
            ('restart', on_it()), *MEETS, ('repeat', NO, 'chat=closed', 30), *GOES_ON, *NO_WORD,
        ]),
    'not-that-one': dict(
        GUARDS="The other MegaMan at the lab, the pad that flickers has a word of his as MegaMan comes to it, then the ROUTE panel as ever. Once, and "
               "there is none without him.",
        NEEDS=NEEDS, START=its_pad(OPENING), STEPS=[
            *ARRIVE, BY_THE_PAD, ('until', 'ways=up', 300), notes(),
            ('restart', its_pad(*AT_THE_LAB, more=f'otherhome={HELPED},')), *ARRIVE, BY_THE_PAD,
            ('until', 'echoface=copy', 200), ('expect', 'ways=none'), paged('chat=closed', 30), notes(NOT_THAT),
            ('repeat', 'by exit; wait 60', 'ways=up', 4), ('expect', 'waykinds=line glitch'),
            ('restart', its_pad(*AT_THE_LAB, more=f'otherhome={HELPED},')), *ARRIVE, BY_THE_PAD, ('until', 'ways=up', 300),
        ]),
    'the-other-sleeve': dict(
        GUARDS="The glass at the lab is clean in the next scene there for a friend, once they have wondered about that word; and never again.",
        NEEDS=NEEDS, START=CAFE, STEPS=CLUB_INVITE + [
            ('restart', f'{in_the_hp(2, OPENING, FIRST_HOME, LATE, LAST_NIGHT, WINDOW, DUST)},storynoted={told(US)}'),
            ('repeat', 'mash A 60', f'camp={FOR_GUTS}', 20), ('expect', 'campclean=yes'), paged('camp=0'), ('until', "place=Lan's HP", 900), FREE,
            notes(SLEEVE),
            ('restart', f'--scene town --seed 2 --dev story={FOR_ANOTHER},storytold={told(DUST)},storynoted={told(US)}'),
            ('until', f'camp={FOR_ANOTHER}', 900), ('expect', 'campclean=no'),
        ]),
}
