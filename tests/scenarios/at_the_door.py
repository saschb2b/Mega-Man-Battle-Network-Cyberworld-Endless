"""Whoever comes up (docs/game/unknown-caller.md, The last fight): it has
stopped on an act's last layer and stands there. The battle for that act's
guardian is with it, what is left goes ahead by the exit pad, and at the lab
Dr. Hikari ends his sentence. Whoever loses to it, or gets no further than
that, finds it an act higher on the next dive."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base_camp import FREE, NEEDS, THANKED, paged, told  # noqa: E402
from both_of_them import AT_THE_LAB, HELPED, VOICE, story  # noqa: E402
from echo_rebuild import CONTINUE, WIN  # noqa: E402
from unknown_caller import ALBUM, DINNER, RISES, SAID_SO, TYPED, YOUR_DAD, in_town, on_layer  # noqa: E402

STOPPED, DOOR = 21, 22
MET, SCARED_BY, SITTER, NAMED = 9, 10, 11, 12   # (storynoted=, a bit each by enum CampNote)
CLOSER_AT, AN_ACT = 28, 1 << 28                 # (... and the acts it has come up since, from here)
CLOSER = 7                                      # (storycall, town.h's TOWN_CALL_CLOSER)
RISEN = (TYPED, ALBUM, RISES, VOICE)
STANDS = (*RISEN, STOPPED)
HEARD = (THANKED, SAID_SO, YOUR_DAD, DINNER)
GREY = 22                                       # (guardians.h's GUARDIAN_NEBULA_GREY, the older Net's legend)


def dive(seed, *scenes):
    """A short net's start, in Lan's room."""
    return f'{in_town(*scenes)},storynoted={told(*HEARD)}'.replace('--seed 5', f'--seed {seed}')


def its_layer(depth, more=''):
    return on_layer(depth, *STANDS, noted=HEARD, more=more)


ARRIVED = [('until', 'chat=open', 1500), ('repeat', 'press A; wait 14', 'held=none', 40)]
TO_THE_ARENA = [('do', 'by arena; wait 60; mash A 200; wait 30; by arena; wait 5'), ('repeat', 'hold AHEAD 3', 'staging=approach', 90)]
IT_FIGHTS = [('repeat', 'press A; wait 30', 'phase=custom', 60), ('expect', 'enemynames=HeatMan'), ('expect', 'barrier=shut')]
IT_FALLS = [('do', 'press START; wait 10; press A; wait 60'), *WIN, ('repeat', 'press A; wait 12', 'staging=logout', 120), ('until', 'caller=round', 300)]

MANY = {
    'it-stands-there': dict(
        GUARDS="The run after the evening it came up begins before anybody is up: it has stopped. Told once, and on the next dives Dad calls "
               "where it stands now, an act higher each, until that is the first act.",
        NEEDS=NEEDS, START=dive(5, *RISEN), STEPS=[
            ('until', f'camp={STOPPED}', 900), ('expect', 'campplace=home'), paged('camp=0'), FREE,
            ('expect', f'storytold={told(STOPPED):x}'), ('expect', 'where=town'), ('expect', 'storycall=0'), ('expect', 'chat=closed'),
            ('restart', dive(5, *RISEN)), ('do', 'wait 300'), ('expect', 'camp=0'), ('expect', f'storycall!={CLOSER}'),
            ('restart', dive(7, *RISEN)), ('until', 'chat=open', 1500), ('expect', 'camp=0'), ('expect', f'storycall={CLOSER}'), paged('chat=closed', 60),
            ('expect', f'storynoted={AN_ACT:x}'),
            ('restart', dive(9, *RISEN)), ('do', 'wait 300'), ('expect', f'storycall!={CLOSER}'), ('expect', f'storynoted={AN_ACT:x}'),
        ]),
    'the-last-fight': dict(
        GUARDS="Nobody waits in the arena but a light. It fights in the guardian's body, says what it has to say, and goes ahead by the exit pad; "
               "at home the lab's scene comes, then what Lan and MegaMan have to say of it, and nothing of it again.",
        NEEDS=NEEDS, START=its_layer(6), STEPS=[
            ('until', 'chat=open', 1500), ('expect', 'caller=waits'), ('expect', 'guardian!~beaten'), *ARRIVED,
            *TO_THE_ARENA, ('until', 'caller=body', 300), ('until', 'chat=open', 900), *IT_FIGHTS, *IT_FALLS,
            ('repeat', 'press A; wait 30', 'caller=ahead', 60), ('expect', f'storynoted={told(MET):x}'), ('expect', 'storytold=0'),
            ('until', 'data=waiting', 400), ('expect', 'barrier=shut'),
            ('restart', f'CYBERWORLD_AUTOPILOT=1 --scene title --guardian 1 --dev onehit,god,wipe,quiet,otherhome={HELPED},'
                        f'{story(*AT_THE_LAB, *STANDS)}'), *CONTINUE[1:],
            ('expect', 'caller=ahead'), ('until', 'exitpad=open', 3000), ('until', 'caller=gone', 200),
            ('until', 'where=town', 3000), ('until', f'camp={DOOR}', 1500), ('expect', 'campplace=lab'), ('expect', 'campback=no'), paged('camp=0', 400),
            ('expect', f'storytold={told(DOOR):x}'),
            ('until', "place=Lan's HP", 900), ('until', f'storynoted={told(MET, SITTER):x}', 900),
        ]),
    'a-quit-before-its-word': dict(
        GUARDS="A quit while it says what it came for: the run goes on at the arena's door, and it stands there again.",
        NEEDS=NEEDS, START=its_layer(6), STEPS=[
            *ARRIVED, *TO_THE_ARENA, ('until', 'chat=open', 900), *IT_FIGHTS, *IT_FALLS, ('expect', 'storynoted=0'),
            ('restart', f'--scene title --guardian 1 --dev quiet,otherhome={HELPED},{story(*AT_THE_LAB, *STANDS)}'), *CONTINUE[1:],
            ('expect', 'caller=waits'), ('expect', 'guardian!~beaten'), ('expect', 'storynoted=0'),
        ]),
    'an-act-higher': dict(
        GUARDS="MegaMan deleted by it: it has come up an act by the next dive, its first words then are others, and nobody but the guardian "
               "waits where it stood.",
        NEEDS=NEEDS, START=its_layer(6, more=',fragile'), STEPS=[
            *ARRIVED, *TO_THE_ARENA, ('until', 'chat=open', 900), ('expect', 'echoface=normal'), *IT_FIGHTS,
            ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'), ('until', 'doing=gameover|scene=title', 3000),
            ('expect', f'storynoted={told(SCARED_BY):x}'),
            ('restart', dive(7, *STANDS)), ('until', 'chat=open', 1500), ('expect', f'storycall={CLOSER}'), paged('chat=closed', 60),
            ('expect', f'storynoted={AN_ACT | told(SCARED_BY):x}'),
            ('restart', its_layer(6)), ('until', 'screen=map', 900), ('do', 'wait 200'), ('expect', 'caller=none'),
            ('restart', its_layer(3)), ('until', 'chat=open', 1500), ('expect', 'caller=waits'), *ARRIVED,
            *TO_THE_ARENA, ('until', 'chat=open', 900), ('expect', 'caller=body'), ('expect', 'echoface=voice'),
        ]),
    'a-legend-comes-first': dict(
        GUARDS="Where somebody bigger than a guardian holds the act's end, it waits for the next dive.",
        NEEDS=NEEDS, START=on_layer(3, *STANDS, noted=(*HEARD, CLOSER_AT)).replace('--guardian 1', f'--guardian {GREY}'), STEPS=[
            ('until', 'screen=map', 900), ('do', 'wait 300'), ('expect', 'caller=none'),
        ]),
    'its-name': dict(
        GUARDS="After that evening, on an act's last layer, it gets its name, once; and what it had called before is not called any more.",
        NEEDS=NEEDS, START=on_layer(2, *STANDS, DOOR, noted=(THANKED, SAID_SO, MET)), STEPS=[   # (the older Net's own words are said there)
            ('until', 'chat=open', 900), paged('chat=closed', 40),
            ('restart', on_layer(3, *STANDS, DOOR, noted=(THANKED, SAID_SO, MET))), ('do', 'wait 500'), ('expect', 'chat=closed'), ('expect', 'storynoted=0'),
            ('restart', on_layer(3, *STANDS, DOOR, noted=(THANKED, SAID_SO, MET, SITTER))),
            ('until', 'chat=open', 900), ('expect', 'echoface=normal'), ('repeat', 'press A; wait 10', 'echoface=copy', 20), paged('chat=closed', 40), FREE,
            ('expect', f'storynoted={told(NAMED):x}'),
            ('restart', on_layer(3, *STANDS, DOOR, noted=(THANKED, SAID_SO, MET, SITTER))), ('do', 'wait 500'), ('expect', 'chat=closed'),
        ]),
}
