"""What it draws (docs/game/unknown.md, What it drew): once it has a name, the
end of a dive has the night it all began as it saw it, before the run's card.
What MegaMan makes of it as the next run begins, what the other one makes of
it on the way down, and what the Archiver and Lan's mother have to say then,
once each."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from at_the_door import DOOR, MET, NAMED, SITTER, STANDS  # noqa: E402
from base_camp import ENDING, FILED, FREE, NEEDS, THANKED, paged, told  # noqa: E402
from both_of_them import AT_THE_LAB, HELPED, RINGS, story  # noqa: E402
from home_mom import JACK_OUT, STAIRS  # noqa: E402
from unknown_caller import AT_THE_SINK, DINNER, SAID_SO, YOUR_DAD, called, in_town, lab, on_layer  # noqa: E402

DREW = 23
WAVED, CAUGHT, FETCHED = 13, 14, 15            # (storynoted=, a bit each by enum CampNote)
IT_WAVED = 8                                   # (storycall, town.h's TOWN_CALL_WAVED)
MOM_LETTER = 32                                # (Profile.mom)
HOME_NOW = (*STANDS, DOOR)
NO_NAME = (THANKED, SAID_SO, YOUR_DAD, DINNER, MET)   # (nor does it get one as long as they haven't heard what it is)
A_NAME = (*NO_NAME, SITTER, NAMED)


def fails(*noted):
    """A short net that ends on its second layer."""
    return (f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 5 --run-depth 2 --setup short --dev fragile,otherhome={HELPED},'
            f'{story(*AT_THE_LAB, *HOME_NOW)},storynoted={told(*noted)}')


def wins():
    """... and one won: its last layer, played by the weak autopilot."""
    return (f'CYBERWORLD_AUTOPILOT=weak --scene emu --seed 3 --run-depth 10 --setup short --dev quiet,otherhome={HELPED},'
            f'{story(*AT_THE_LAB, *HOME_NOW)},storynoted={told(*A_NAME)}')


def begins(seed, *noted):
    """A run's start in Lan's room, the drawing seen."""
    return f'{in_town(*HOME_NOW, DREW)},storynoted={told(*A_NAME, *noted)}'.replace('--seed 5', f'--seed {seed}')


THE_CARD = [('until', f'title=summary|camp={DREW}', 14000), ('expect', 'title=summary')]
THE_ARCHIVER = ('do', 'place -144 84 3; wait 20; press A; wait 65')

MANY = {
    'it-draws': dict(
        GUARDS="The dive after it got its name is lost: it draws, and Lan has come up to the lab. Then the run's card, and at the next loss the "
               "card alone. It has nothing to draw as long as nobody has named it. What that raised hand was MegaMan says as another dive begins, "
               "not as this one goes on.",
        NEEDS=NEEDS, START=fails(*NO_NAME), STEPS=[
            *THE_CARD,
            ('restart', fails(*A_NAME)), ('until', f'camp={DREW}', 14000), ('expect', 'campplace=lab'), ('expect', 'campback=no'),
            paged('campdraws=1', 40), paged('campdraws=4', 200), paged('campdraws=6', 100), paged('title=summary', 100),
            ('expect', 'ended=deleted'),
            ('restart', begins(5)), ('do', 'wait 300'), ('expect', f'storytold={told(DREW):x}'), ('expect', f'storycall!={IT_WAVED}'),
            ('restart', fails(*A_NAME)), *THE_CARD,
        ]),
    'instead-of-a-look-back': dict(
        GUARDS="A short net won once it has its name: the drawing, and the run's card after it. The next one won looks back on the first one's "
               "end again.",
        NEEDS=NEEDS, START=wins(), STEPS=[
            ('until', 'exitpad=open', 9000), ('until', f'camp={DREW}', 3000), paged('title=summary', 400),
            ('expect', 'ended=won'),
            ('restart', wins()), ('until', 'exitpad=open', 9000), ('until', f'camp={ENDING}', 3000), ('expect', 'campback=yes'),
            ('expect', f'storytold={told(DREW):x}'),
        ]),
    'start-leads-on': dict(
        GUARDS="START in the drawing leads to the run's card, and it counts as seen.",
        NEEDS=NEEDS, START=wins(), STEPS=[
            ('until', 'exitpad=open', 9000), ('until', f'camp={DREW}', 3000), ('until', 'campdraws=1', 600), ('do', 'press START; wait 90'),
            ('expect', 'title=summary'),
            ('restart', begins(3)), ('until', 'where=town', 900), ('expect', f'storytold={told(DREW):x}'), ('expect', 'storynow=0'),
        ]),
    'it-was-waving': dict(
        GUARDS="As the next dive begins MegaMan has seen what that raised hand was, once.",
        NEEDS=NEEDS, START=begins(7), STEPS=[
            ('until', 'chat=open', 1500), ('expect', 'camp=0'), ('expect', f'storycall={IT_WAVED}'), paged('chat=closed', 60), FREE,
            ('expect', f'storynoted={told(WAVED):x}'),
            ('restart', begins(9)), ('do', 'wait 300'), ('expect', f'storycall!={IT_WAVED}'),
        ]),
    'what-was-after-him': dict(
        GUARDS="On an act's last layer the other MegaMan has seen himself in one of its drawings, falling, once; and not before they know that it "
               "waves.",
        NEEDS=NEEDS, START=on_layer(2, *HOME_NOW, DREW, noted=A_NAME), STEPS=[   # (the older Net's own words are said there)
            ('until', 'chat=open', 900), paged('chat=closed', 40),
            ('restart', on_layer(3, *HOME_NOW, DREW, noted=A_NAME)), ('do', 'wait 500'), ('expect', 'chat=closed'), ('expect', 'storynoted=0'),
            *called(on_layer(3, *HOME_NOW, DREW, noted=(*A_NAME, WAVED)), CAUGHT, face='copy'),
        ]),
    'he-said-thanks': dict(
        GUARDS="The Archiver, who had missed no gift, has had somebody come for them: said once, before his file opens.",
        NEEDS=NEEDS, START=f'{lab(3, *HOME_NOW, DREW)}'.replace(f'storynoted={told(THANKED)}', f'storynoted={told(0, *A_NAME, FILED)}'), STEPS=[
            *RINGS, THE_ARCHIVER, ('expect', 'chat=open'), ('expect', 'screen!=archive'), ('expect', f'storynoted={told(FETCHED):x}'),
            ('repeat', 'press A; wait 24', 'screen=archive', 20), ('do', 'press B; wait 30'), FREE,
            THE_ARCHIVER, ('expect', 'screen=archive'),
        ]),
    'to-the-right-house': dict(
        GUARDS="Lan's mother on a letter that did not go to the old house, once.",
        NEEDS=NEEDS, START=lab(3, DREW), STEPS=[
            *RINGS, *JACK_OUT, FREE, *STAIRS, *AT_THE_SINK, ('expect', f'momheard={MOM_LETTER}'),
        ]),
}
