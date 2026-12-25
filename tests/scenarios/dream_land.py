"""Dream Land (docs/game/dream-land.md): Lan lies down for a nap, and every
scene of the story he has been told can be seen again, in the order the
story has them. Nothing of the run or the profile changes by it, and he
wakes beside his bed."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base_camp import ENDING, FELL, FIRST_HOME, FREE, LAST_NIGHT, LATE, NEEDS, OPENING, ROOM, TO_LAN, WINDOW, paged, told  # noqa: E402
from home_jackin import JACK_IN  # noqa: E402
from home_mom import JACK_OUT, STAIRS  # noqa: E402
from home_pet import CONTINUE  # noqa: E402
from keynote import NOTHING_SAID  # noqa: E402
from new_game_reaches_the_net import STEPS as NEW_GAME  # noqa: E402
from unknown_caller import AT_THE_SINK  # noqa: E402

NAP, DREAMS = 26, 27                   # (camp=, enum CampScene's two that the profile keeps nothing of)
BREAKFAST, SHH = 24, 25
EVERYTHING = told(*range(OPENING, SHH + 1))
NAMED, TOLD_BY = 12, 27                # (storynoted=, a bit each by enum CampNote)
MOM_NAP = 128                          # (Profile.mom)
# The story's order: that night, his way home after the first loss, the evenings, the last night, the end, and what comes after it
IN_ORDER = (1, 5, 2, 3, 4, 6, 17, 10, 11, 12, 13, 14, 7, 8, 9, 15, 18, 19, 20, 21, 22, 23, 24, 25)

HELD = 'storytold storynoted storynow storycount hp zenny bugfrags folder chips subchips'
CALL = [('until', 'chat=open', 1500), paged('chat=closed', 60), FREE]    # (Dad's, as any run begins)
ASKED = [('do', 'place -20 56 1; wait 20'), ('repeat', 'press A; wait 30', 'chat=open', 4), ('repeat', 'press A; wait 30', 'choice=2/2', 10)]
YES = [('do', 'press LEFT; wait 20; press A; wait 4'), ('until', f'camp={NAP}', 60), ('expect', 'campplace=home')]
ASLEEP = [('until', f'camp={DREAMS}', 1200), ('until', 'dreamname=gone', 900), ('expect', 'place=Dream Land')]
AWAKE = [('do', 'press B; wait 10'), paged('camp=0', 60), FREE, ('expect', "place=Lan's Room")]


def begins(*scenes, noted=(), more=''):
    """A run's start, those scenes told before."""
    return f'{ROOM},storytold={told(*scenes)},storynoted={told(*noted)}{more}'


def straight_to(bits):
    """Dream Land alone, as its rehearsal has it."""
    return f'CYBERWORLD_STATE_POS=1 --scene town --seed 2 --dev story={DREAMS},storytold={bits}'


AFTER_ACT_2 = f'story=99,storytold={told(OPENING, FIRST_HOME, LATE, WINDOW)}'
IN_THE_EVENING = [('repeat', 'mash A 60', 'held=none', 20), *JACK_OUT, FREE, ('expect', 'hour=evening')]    # (from Lan's HP to his room)


def between_acts():
    return f'CYBERWORLD_STATE_POS=1 --scene home --run-depth 7 --seed 3 --setup short --dev {AFTER_ACT_2}'


# (for tools/ui_stories.py: with what a first run tells; with that and what comes after "What it drew"; and past the name in the sky)
FIRST_RUN = straight_to(told(OPENING, FELL, FIRST_HOME, LATE, LAST_NIGHT, ENDING))
DREW_IT = told(OPENING, FIRST_HOME, LATE, ENDING, 23)
NAMED_IT = [('until', 'dreamname=gone', 1200)]


def dreams(n, scene):
    """The dream he is at, and in it."""
    return [('until', f'dreamat={n}', 200), ('expect', f'dreamscene={scene}'), ('do', 'press A; wait 60'), ('until', f'camp={scene}', 300)]


def back(n):
    return [('until', f'camp={DREAMS}', 300), ('until', 'dreamsteps>0', 300), ('expect', f'dreamat={n}')]


MANY = {
    'a-nap': dict(
        GUARDS="A at Lan's bed has him asked whether he takes a nap, with No under the cursor. Asleep he has what he was told so far, in the story's order; "
               "a scene seen to its end leads back to its place, and awake he is free beside his bed, the run and the profile as they were.",
        NEEDS=NEEDS, START=begins(OPENING, FIRST_HOME, FELL), STEPS=[
            *CALL, ('keep', HELD),
            *ASKED, ('do', 'press A; wait 60'), ('expect', 'camp=0'), FREE,
            *ASKED, *YES, *ASLEEP,
            ('expect', 'dreams=3'), ('expect', 'dreamat=1'), ('expect', f'dreamscene={OPENING}'),
            ('do', 'press LEFT; wait 40'), ('expect', 'dreamat=1'),
            ('do', 'press RIGHT; wait 40'), ('expect', f'dreamscene={FELL}'),
            ('do', 'press RIGHT; press RIGHT; wait 60'), *dreams(3, FIRST_HOME),
            ('expect', 'campplace=lab'), ('expect', "place=Dad's lab"), ('expect', 'storynow=0'),
            paged(f'camp={DREAMS}', 300), *back(3),
            *AWAKE, ('same', HELD),
            ('do', 'hold DOWN 30; wait 10'), ('expect', 'held=none'),
            ('do', 'press START; wait 40'), ('expect', 'screen=pet'), ('repeat', 'press B; wait 40', 'screen=town'),
            *JACK_IN, ('expect', "place=Lan's HP"),
        ]),
    'every-one-of-them': dict(
        GUARDS="Everything told: each scene begins from its place in the row, where Lan dreamt it and at its own hour, START ends it, and nothing the "
               "pad does under the black on the way back is taken for more.",
        NEEDS=NEEDS, START=straight_to(EVERYTHING), STEPS=[
            *NAMED_IT, ('expect', f'dreams={len(IN_ORDER)}'),
            *(step for n, scene in enumerate(IN_ORDER, 1) for step in (
                *dreams(n, scene), ('until', 'campblack=0', 300), ('expect', 'campback=no'),
                ('repeat', 'press START; wait 40', f'camp={DREAMS}', 6), ('do', 'press START; press B; wait 2'),
                *back(n), ('do', 'press RIGHT; wait 30'))),
            ('expect', f'dreamat={len(IN_ORDER)}'),
        ]),
    'the-window-is-the-evenings': dict(
        GUARDS="Lan at his window is the end of that evening's scene: a dream of its own only for whoever saw it without the rest.",
        NEEDS=NEEDS, START=straight_to(told(OPENING, WINDOW)), STEPS=[
            *NAMED_IT, ('expect', 'dreams=2'), ('do', 'press RIGHT; wait 40'), ('expect', f'dreamscene={WINDOW}'),
            ('restart', straight_to(told(OPENING, LATE, WINDOW))),
            *NAMED_IT, ('expect', 'dreams=2'), ('do', 'press RIGHT; wait 40'), ('expect', f'dreamscene={LATE}'),
        ]),
    'that-breakfast-again': dict(
        GUARDS="The kitchen with all of them in it is there for as long as he dreams of it: left by START or seen to its end, the house is the run's own "
               "after it, his father at work.",
        NEEDS=NEEDS, START=begins(OPENING, BREAKFAST), STEPS=[
            *CALL, *ASKED, *YES, *ASLEEP, ('do', 'press RIGHT; wait 40'),
            *dreams(2, BREAKFAST), paged('campplace=home', 200), ('do', 'wait 60; press START; wait 30'), *back(2),
            *dreams(2, BREAKFAST), paged('campplace=home', 200), paged('campplace=house', 100), paged('campplace=lab', 200),
            paged(f'camp={DREAMS}', 200), *back(2),
            *AWAKE, *STAIRS, ('expect', 'dad=out'), ('expect', 'hour=morning'),
        ]),
    'who-tells-him': dict(
        GUARDS="Once it has a name, Lan hears from MegaMan whose light he dreams by, after the first dream he has had since, and not again. A nap with no "
               "dream in it says nothing of that.",
        NEEDS=NEEDS, START=begins(OPENING, FIRST_HOME, noted=(NAMED,)), STEPS=[
            *CALL, *ASKED, *YES, *ASLEEP, *AWAKE, ('expect', 'storynoted=0'),
            *ASKED, *YES, *ASLEEP, *dreams(1, OPENING), ('repeat', 'press START; wait 60', f'camp={DREAMS}', 6), *back(1),
            *AWAKE, ('expect', f'storynoted={told(TOLD_BY):x}'),
        ]),
    'start-through-it': dict(
        GUARDS="START on his way to sleep, in Dream Land and as he wakes: each ends that part alone, and Lan stands beside his bed with the PET closed.",
        NEEDS=NEEDS, START=begins(OPENING), STEPS=[
            *CALL, *ASKED, *YES, ('do', 'wait 20; press START; wait 40'), ('until', 'dreamname=gone', 900), ('expect', f'camp={DREAMS}'),
            ('do', 'press START; wait 160'), ('expect', f'camp={DREAMS}'), ('do', 'press START; wait 60'),
            ('expect', 'camp=0'), FREE, ('expect', "place=Lan's Room"), ('expect', 'screen=town'), ('expect', 'chat=closed'),
        ]),
    'home-in-the-evening': dict(
        GUARDS="A nap between two acts, MegaMan jacked out for it: the room at the run's hour, and R takes him back to Lan's HP after it.",
        NEEDS=NEEDS, START=between_acts(), STEPS=[
            *IN_THE_EVENING, ('keep', HELD + ' portals ahead'),
            *ASKED, *YES, *ASLEEP, ('expect', 'dreams=3'), *dreams(1, OPENING), ('repeat', 'press START; wait 60', f'camp={DREAMS}', 6), *back(1),
            *AWAKE, ('expect', 'hour=evening'), *JACK_IN, ('same', HELD + ' portals ahead'),
        ]),
    'quit-in-a-dream': dict(
        GUARDS="The game quit in the middle of a dream: the run is where it was left, at home, and nothing of the dream is there to be finished.",
        NEEDS=NEEDS, START=between_acts(), STEPS=[
            *IN_THE_EVENING, ('keep', HELD + ' portals ahead'), *ASKED, *YES, *ASLEEP,
            ('do', 'press RIGHT; wait 40'), *dreams(2, FIRST_HOME), ('until', 'chat=open', 900),
            ('restart', f'CYBERWORLD_STATE_POS=1 --scene title --dev quiet,{AFTER_ACT_2}'), *CONTINUE[:3], ('until', 'screen=town|screen=map', 2400),
            ('repeat', 'mash A 60', 'held=none', 20), ('expect', 'camp=0'), ('expect', 'storynow=0'), ('same', HELD + ' portals ahead'),
        ]),
    'up-for-a-minute': dict(
        GUARDS="On the morning Lan was shouted awake his bed has only MegaMan's word that he JUST got up; where the run tells no story, or nothing of it "
               "has been told, BN6's own.",
        NEEDS=NEEDS, START=ROOM, STEPS=[
            ('until', f'camp={OPENING}', 600), *TO_LAN, ('expect', 'campmorning=1'),
            ('do', 'place -20 56 1; wait 20'), ('repeat', 'press A; wait 30', 'chat=open', 4), ('expect', 'talk=director'),
            ('repeat', 'press A; wait 30', 'chat=closed', 6), ('do', 'wait 60'), ('expect', 'camp=0'), FREE,
            ('restart', 'CYBERWORLD_STATE_POS=1 --scene town --seed 2'), *CALL,
            ('do', 'place -20 56 1; wait 20'), ('repeat', 'press A; wait 30', 'chat=open', 4), ('expect', 'talk=none'),
            ('repeat', 'press A; wait 30', 'chat=closed', 6), ('do', 'wait 60'), ('expect', 'camp=0'), FREE,
        ]),
    'she-says-so': dict(
        GUARDS="Lan's mother has him lie down a little, once, in a run he has something to dream of.",
        NEEDS=NEEDS, START=begins(OPENING, FIRST_HOME, FELL, LATE, LAST_NIGHT, ENDING), STEPS=[
            *CALL, *STAIRS, ('expect', 'momheard=0'), *AT_THE_SINK, ('expect', f'momheard={MOM_NAP}'),
            ('restart', 'CYBERWORLD_STATE_POS=1 --scene town --seed 2'), *CALL, *STAIRS, *AT_THE_SINK, ('expect', f'momheard={MOM_NAP}'),
        ]),
    'no-mail-after-a-nap': dict(
        GUARDS="A run that began with a scene keeps SciLab's mail back, and still does once Lan has had a nap in it.",
        NEEDS=NEEDS, START='CYBERWORLD_STATE_POS=1 --scene town --seed 2', STEPS=[
            *CALL, ('restart', 'CYBERWORLD_KEYNOTE=on CYBERWORLD_STATE_POS=1 --scene title --dev quiet,runs=3,story=99'),
            *NEW_GAME[:-2], ('until', f'camp={OPENING}', 600), ('expect', 'campback=yes'), *TO_LAN[:2], *CALL,
            *ASKED, *YES, *ASLEEP, *AWAKE, *JACK_IN[:2], ('repeat', 'mash A 60', 'held=none', 20), *NOTHING_SAID,
        ]),
}
