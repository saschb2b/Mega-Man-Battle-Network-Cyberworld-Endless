"""The breakfast he promised that night (docs/game/unknown.md, Is it
breakfast?). As the dive begins after they know that it waved, the game's
first picture stands there once more, and this time he goes home. Then what
everybody has to say of it, the other MegaMan's two calls about who is at
work down there, and the story's last evening, each once."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import netcafe  # noqa: E402
from base_camp import FREE, NEEDS, paged, told  # noqa: E402
from battle_duel import ARRIVE as CHAUD_CALLS  # noqa: E402
from both_of_them import AT_THE_LAB, HELPED, TO_THE_TABLE, story  # noqa: E402
from home_mom import JACK_OUT, STAIRS, asks  # noqa: E402
from unknown_caller import AT_THE_SINK  # noqa: E402
from what_it_drew import A_NAME, CAUGHT, DREW, FETCHED, HOME_NOW, THE_CARD, WAVED, begins, fails  # noqa: E402

BREAKFAST, SHH = 24, 25
GOING, BED, LUCKY, PICKED_UP, TOMORROW, COUNTED = 16, 17, 18, 19, 20, 21   # (storynoted=, a bit each by enum CampNote)
FED, IT_GOES, NO_SLEEP = 9, 10, 11                                         # (storycall, town.h's TOWN_CALL_FED and after)
MOM_LETTER, MOM_SIX = 32, 64                                               # (Profile.mom)
KNOWN = (*A_NAME, WAVED, CAUGHT, FETCHED)
SO_FAR = (*HOME_NOW, DREW, BREAKFAST)


def after(seed, *noted):
    """A run's start in Lan's room, the breakfast eaten."""
    return begins(seed, WAVED, *noted).replace(story(*AT_THE_LAB, *HOME_NOW, DREW), story(*AT_THE_LAB, *SO_FAR))


def with_all(more='', *noted, scenes=SO_FAR):
    return f'{more}otherhome={HELPED},{story(*AT_THE_LAB, *scenes)},storynoted={told(*KNOWN, *noted)}'


def act_ends(seed, *noted):
    """A short net's first act on its last layer, played by the autopilot."""
    return (f'CYBERWORLD_AUTOPILOT=1 --scene emu --seed {seed} --run-depth 3 --setup short --guardian 1 '
            f"--dev {with_all('onehit,god,wipe,quiet,', *noted)}")


def says(start, call, *noted):
    """The other MegaMan's word as a run begins, and the notes the profile has then."""
    return [('restart', start), ('until', 'chat=open', 1500), ('expect', 'camp=0'), ('expect', f'storycall={call}'), paged('chat=closed', 60), FREE,
            ('expect', f'storynoted={told(*noted):x}')]


def silent(start):
    return [('restart', start), ('do', 'wait 300'), ('expect', 'camp=0'), ('expect', 'storycall=0')]


def parts(whose):
    """An act's last pad taken, and who said goodbye there first."""
    return [('until', 'exitpad=open', 9000), ('until', 'where=town', 6000), ('expect', f'goodbye={whose}')]


BY_THE_BAR = asks(4, -80, 1)      # (Dad, on that morning)
TO_THE_BUS_STOP, AT_THE_BUS_STOP = netcafe.WALK[:6], netcafe.WALK[6]

MANY = {
    'he-goes-home': dict(
        GUARDS="The dive after they know that it waved begins at 4:12 in the lab, as the game did. This time he goes: Lan's room, the kitchen with all of "
               "them in it, and the lab again with nobody there. Then it is Lan's room and day, nobody rings, and Dad is downstairs with his wife. "
               "The next dive begins with the other MegaMan's word instead, and he is out.",
        NEEDS=NEEDS, START=begins(5, WAVED), STEPS=[
            ('until', f'camp={BREAKFAST}', 900), ('expect', 'campplace=lab'), ('expect', 'campback=no'),
            paged('campplace=home', 200), paged('campplace=house', 100), paged('campplace=lab', 200), paged('camp=0', 200),
            ('until', 'chat=open', 1500), ('expect', "place=Lan's Room"), ('expect', f'storycall={FED}'), paged('chat=closed', 60), FREE,
            ('expect', f'storytold={told(BREAKFAST):x}'),
            *STAIRS, ('expect', 'dad=home'), *BY_THE_BAR, *BY_THE_BAR, *AT_THE_SINK, ('expect', 'dad=home'),
            ('restart', begins(7, WAVED)), ('until', 'chat=open', 1500), ('expect', 'camp=0'), ('expect', f'storycall={IT_GOES}'), paged('chat=closed', 60),
            FREE, *STAIRS, ('expect', 'dad=out'),
        ]),
    'start-leads-home': dict(
        GUARDS="START at the lab leads to the way home, in Lan's room, and there to the run. It counts as seen, and he has made breakfast all the same.",
        NEEDS=NEEDS, START=begins(5, WAVED), STEPS=[
            ('until', f'camp={BREAKFAST}', 900), ('do', 'wait 300; press START; wait 90'), ('expect', f'camp={BREAKFAST}'), ('expect', 'campplace=home'),
            ('do', 'wait 60; press START'), ('until', 'camp=0', 300), ('until', 'chat=open', 1500), ('expect', f'storycall={FED}'),
            paged('chat=closed', 60), FREE, ('expect', f'storytold={told(BREAKFAST):x}'), *STAIRS, ('expect', 'dad=home'),
        ]),
    'nobody-goes-alone': dict(
        GUARDS="Two more dives begin with the other MegaMan: that it is at work down there, and that it won't go to sleep. One a dive, once each.",
        NEEDS=NEEDS, START=after(5), STEPS=[
            *says(after(7), IT_GOES, GOING), *silent(after(7)), *says(after(9), NO_SLEEP, GOING, BED), *silent(after(9)), *silent(after(11)),
        ]),
    'which-one': dict(
        GUARDS="Once it wouldn't go to sleep, the end of a dive has the story's last evening before the run's card, two low notes in its dark. The next "
               "loss has the card alone.",
        NEEDS=NEEDS, START=fails(*KNOWN, GOING, BED).replace(story(*AT_THE_LAB, *HOME_NOW), story(*AT_THE_LAB, *SO_FAR)), STEPS=[
            ('until', f'camp={SHH}', 14000), ('expect', 'campplace=lab'), ('expect', 'lownotes=0'), paged('lownotes=2', 400),
            paged('title=summary', 100), ('expect', 'ended=deleted'),
            ('restart', fails(*KNOWN, GOING, BED).replace(story(*AT_THE_LAB, *HOME_NOW), story(*AT_THE_LAB, *SO_FAR))), *THE_CARD,
        ]),
    'a-sixth-plate': dict(
        GUARDS="Dad home for dinner after that morning: five plates are the first to be asked about, and the next time it is six, once.",
        NEEDS=NEEDS, START=f'CYBERWORLD_STATE_POS=1 --scene home --run-depth 10 --seed 3 --setup short --dev {with_all()}', STEPS=[
            step for seed, heard in ((3, 0), (5, MOM_SIX), (7, MOM_SIX)) for step in (
                ('restart', f'CYBERWORLD_STATE_POS=1 --scene home --run-depth 10 --seed {seed} --setup short --dev {with_all()}'),
                ('repeat', 'mash A 60', 'held=none', 20), *JACK_OUT, *TO_THE_TABLE, ('expect', 'dad=home'), *BY_THE_BAR,
                ('expect', 'momfive=1'), ('expect', f'momheard={heard}'))
        ]),
    'lucky-you': dict(
        GUARDS="Chaud has heard of it the next time he is on the line, once.",
        NEEDS=NEEDS, START=f"--scene emu --seed 1 --run-depth 2 --dev {with_all('duels=1,')} --talk duel:700", STEPS=[
            *CHAUD_CALLS, ('expect', f'storynoted~{told(LUCKY):x}'),
        ]),
    'it-said-unknown': dict(
        GUARDS="Mayl has been rung as well, and at the bus stop it comes before what she stands there for. Said once.",
        NEEDS=NEEDS, START=f'room --dev friends=1,{with_all()}', STEPS=[   # (the run began with his word on where it is)
            *TO_THE_BUS_STOP, AT_THE_BUS_STOP, ('expect', f'storynoted={told(GOING, PICKED_UP):x}'), ('expect', 'friends~walk 0'), netcafe.PAGED, FREE,
            AT_THE_BUS_STOP, ('expect', 'friends~walk 1'),
        ]),
    'thats-three': dict(
        GUARDS="Yai, met in AsterLand and asked again, hears of the old address, and that it is his third. Said once.",
        NEEDS=NEEDS, START=f'room --dev friends=1,{with_all("", GOING, BED, PICKED_UP)}', STEPS=[
            *netcafe.WALK, netcafe.pick(2), netcafe.PAGED, FREE, *netcafe.YAI, ('expect', 'friends~walk 3 visits 2'), netcafe.PAGED, FREE,
            ('expect', 'storynoted=0'), netcafe.YAI[-1], ('expect', f'storynoted={told(COUNTED):x}'), netcafe.PAGED, FREE,
            netcafe.YAI[-1], ('expect', 'chat=open'), ('expect', f'storynoted={told(COUNTED):x}'),
        ]),
    'see-you-tomorrow': dict(
        GUARDS="Its work down there known, MegaMan says goodbye to it on the way to an act's last pad and it says so back. From then on it is the one who "
               "says so first, at one act's end in every other run. Before they know, nobody says anything there.",
        NEEDS=NEEDS, START=act_ends(4), STEPS=[
            *parts('none'), ('expect', 'storynoted=0'),
            ('restart', act_ends(5, GOING)), *parts('his'), ('expect', f'storynoted={told(TOMORROW):x}'),
            ('restart', act_ends(6, GOING)), *parts('its'),
            ('restart', act_ends(7, GOING)), *parts('none'),
            ('restart', act_ends(8, GOING)), *parts('none'),
        ]),
}
