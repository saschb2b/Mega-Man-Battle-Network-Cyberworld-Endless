"""The caller nobody knows (docs/game/unknown-caller.md), once the other
MegaMan has rung from the lab: what Dad was at the night it began, everywhere
MegaMan has ever been, and that it comes up, a step a dive. Its calls on the
way down, and what is said of it in between, once each."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base_camp import FREE, NEEDS, OPENING, THANKED, paged, told  # noqa: E402
from both_of_them import AT_THE_LAB, CALLING, HE_IS_HOME, HELPED, RINGS, VOICE, in_the_hp, story  # noqa: E402
from home_mom import JACK_OUT, STAIRS, asks  # noqa: E402

TYPED, ALBUM, RISES = 18, 19, 20
YOUR_DAD, DINNER, SAID_SO, BOTTOM = 5, 6, 7, 8   # (storynoted=, a bit each by enum CampNote)
SCARED = 6                                       # (storycall, town.h's TOWN_CALL_SCARED)
MOM_COPIES, MOM_RANG = 8, 16                     # (Profile.mom)


def lab(seed, *scenes):
    """MegaMan just home from a run's first act, the other one at the lab, Lan's thanks for the gift said. (Odd seeds: to his calls 4 and 5
    are one run, other_mega.c's this_run.)"""
    return f'{in_the_hp(HELPED, seed, *AT_THE_LAB, *scenes)},storynoted={told(THANKED)}'


def in_a_short_net(*scenes):
    return f'CYBERWORLD_STATE_POS=1 --scene home --run-depth 4 --seed 3 --setup short --dev otherhome={HELPED},{story(*scenes)}'


def on_layer(depth, *scenes, noted=(), more=''):
    """MegaMan arriving there in a short net, the other one at the lab."""
    return (f'--scene emu --seed 3 --run-depth {depth} --setup short --guardian 1 --dev quiet,otherhome={HELPED},'
            f'{story(*AT_THE_LAB, *scenes)},storynoted={told(*noted)}{more}')


def in_town(*scenes):
    return f'--scene town --seed 5 --setup short --dev otherhome={HELPED},{story(*AT_THE_LAB, *scenes)}'


AT_THE_SINK = asks(68, -86, 7)   # (Lan's mother, by day)
NOTHING = [('repeat', 'mash A 60', 'held=none', 20), ('do', 'wait 200'), ('expect', 'camp=0')]


def seen(scene, start):
    return [('restart', start), ('repeat', 'mash A 60', f'camp={scene}', 20), ('expect', 'campplace=lab'), paged('camp=0', 400),
            ('until', "place=Lan's HP", 900), FREE]


def called(start, note, face='voice'):
    """A call as MegaMan arrives, heard to its end, and not again on that layer of another run."""
    return [('restart', start), ('until', 'chat=open', 900), ('until', f'echoface={face}', 200), paged('chat=closed', 40), FREE,
            ('expect', f'storynoted~{told(note):x}'),
            ('restart', start), ('do', 'wait 500'), ('expect', 'chat=closed')]


MANY = {
    'a-step-a-dive': dict(
        GUARDS="Each step of it is told at the lab on a way home of its own dive, after the other MegaMan's first call. From then on it comes "
               "before that dive's call, which waits for the next way home. The last of the three waits until Lan has asked his dad about it, as "
               "a run begins.",
        NEEDS=NEEDS, START=lab(3), STEPS=[
            *RINGS, ('do', 'wait 300'), ('expect', 'camp=0'),
            *seen(TYPED, lab(3)), ('expect', f'storytold={told(TYPED):x}'),
            ('restart', lab(3)), *NOTHING,
            *seen(ALBUM, lab(5)), ('expect', f'storytold={told(TYPED, ALBUM):x}'), ('expect', 'othercalls=1'),
            ('restart', lab(5)), *RINGS, ('expect', 'othercalls=2'),
            ('restart', lab(7)), *RINGS,
            ('restart', lab(7)), *NOTHING,
            ('restart', in_town(VOICE)), ('until', 'chat=open', 1500), ('expect', f'storycall={SCARED}'), paged('chat=closed', 60),
            ('expect', f'storynoted={told(SAID_SO):x}'),
            *seen(RISES, lab(7)), ('expect', f'storytold={told(TYPED, ALBUM, RISES):x}'),
            ('restart', in_town(VOICE)), ('until', 'chat=open', 1500), ('expect', f'storycall!={SCARED}'),
        ]),
    'nothing-older': dict(
        GUARDS="The other MegaMan fetched before any short net was won: the scenes from before he was there are over, in a short net as well.",
        NEEDS=NEEDS, START=in_a_short_net(OPENING, CALLING, HE_IS_HOME), STEPS=[
            *RINGS, ('expect', 'camp=0'),
            *seen(TYPED, in_a_short_net(OPENING, CALLING, HE_IS_HOME)),
        ]),
    'deleted-on-the-way': dict(
        GUARDS="A run that ends before its first way home has that dive's step before the summary.",
        NEEDS=NEEDS, START=lab(3), STEPS=[
            *RINGS,
            ('restart', f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 4 --run-depth 2 --setup short --dev fragile,otherhome={HELPED},{story(*AT_THE_LAB)}'),
            ('until', f'camp={TYPED}', 14000),
            paged('title=summary', 400),
            ('expect', 'ended=deleted'),
        ]),
    'its-your-dad': dict(
        GUARDS="On an act's last layer, a layer after Chaud's call, it says what MegaMan called on the first morning, another light on the face: "
               "once, and it is the first call of its they hear.",
        NEEDS=NEEDS, START=on_layer(2, TYPED), STEPS=[
            ('until', 'chat=open', 900), ('expect', 'echoface=normal'), paged('chat=closed', 40), ('expect', 'storynoted=0'),
            *called(on_layer(3, TYPED), YOUR_DAD), ('expect', f'storytold={told(VOICE):x}'),
        ]),
    'somebodys-dinner': dict(
        GUARDS="Dad asked about it, it says what MegaMan said to him on the phone, on an act's last layer, once.",
        NEEDS=NEEDS, START=on_layer(4, TYPED, ALBUM, VOICE, noted=(YOUR_DAD, SAID_SO)), STEPS=[
            ('do', 'wait 300'), ('expect', 'storynoted=0'),
            *called(on_layer(6, TYPED, ALBUM, VOICE, noted=(YOUR_DAD, SAID_SO)), DINNER),
        ]),
    'whose-page-growls': dict(
        GUARDS="The pages of his log seen, MegaMan says at the Nest what growls down there, once.",
        NEEDS=NEEDS, START=on_layer(10, TYPED, ALBUM), STEPS=[
            ('until', 'chat=open', 900), paged('chat=closed', 40),
            ('expect', f'storynoted={told(BOTTOM):x}'),
            ('restart', on_layer(10, TYPED, ALBUM)), ('until', 'chat=open', 900), paged('chat=closed', 40),
            ('expect', f'storynoted={told(BOTTOM):x}'),
        ]),
    'she-says-so-too': dict(
        GUARDS="Lan's mother on what copies everything it sees, and on a call Lan never made, once each.",
        NEEDS=NEEDS, START=lab(3, TYPED, ALBUM), STEPS=[
            *RINGS, *JACK_OUT, FREE, *STAIRS, *AT_THE_SINK, ('expect', f'momheard={MOM_COPIES}'),
            ('restart', lab(3, TYPED, ALBUM, RISES)),
            ('repeat', 'mash A 60', 'held=none', 20), *JACK_OUT, FREE, *STAIRS, *AT_THE_SINK, ('expect', f'momheard={MOM_COPIES | MOM_RANG}'),
        ]),
}
