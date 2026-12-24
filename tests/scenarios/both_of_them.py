"""The other MegaMan brought home (docs/game/both-of-them.md): the lab sees
him wait where the last endless run was lost, Dad sends them there, and a
run brings him home, whether MegaMan sent him HP or had to beat him first.
What he remembers is the profile's, across runs and quits. Once he lives at
the lab he calls them, and whoever calls down there is somebody else."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base_camp import DUST, ENDING, FELL, FIRST_HOME, FREE, LAST_NIGHT, LATE, NEEDS, OPENING, TWO_SIGNALS, paged, told  # noqa: E402
from echo_rebuild import ARRIVE, CONTINUE, DELETED, GIVE, OFFER, ambush  # noqa: E402
from home_mom import CALLED as TO_THE_TABLE, JACK_OUT, asks  # noqa: E402

CALLING, HE_IS_HOME, VOICE, CALLED = 9, 15, 27, 28   # (the last two no scenes: a call that was not his, and Dad told Lan who calls)
BEFORE = (OPENING, FIRST_HOME, LATE, LAST_NIGHT, FELL, ENDING, DUST, TWO_SIGNALS)
AT_THE_LAB = (*BEFORE, CALLING, HE_IS_HOME)
LATER = (18, 19, 20)   # (the evenings about who else calls: unknown_caller.py)
HELPED = 1   # (--dev otherhome=, enum OtherHome)


def story(*scenes):
    return f'story=99,storytold={told(*scenes)}'


def with_story(steps, *scenes):
    """Another module's steps, each start of theirs told the story as far as `scenes`."""
    return [(s[0], f'{s[1]},{story(*scenes)}') if s[0] == 'restart' else s for s in steps]


def lost(depth, *scenes):
    """An endless run lost on this layer, the story as far as `scenes`."""
    return f'--scene emu --seed 1 --run-depth {depth} --dev fragile,{story(*scenes)}'


def dive(depth, *scenes, more=''):
    """The next one, on this layer, HeatMan its act's guardian."""
    return f'--scene emu --seed 3 --run-depth {depth} --guardian 1 --dev quiet,{story(*scenes)}{more}'


def in_the_hp(how, seed, *scenes):
    """MegaMan just home from an endless run's first act, him home as `how`."""
    return f'CYBERWORLD_STATE_POS=1 --scene home --run-depth 4 --seed {seed} --setup endless --dev otherhome={how},{story(*scenes)}'


# The autopilot goes on with the run that was saved
GOES_ON = [('restart', f'CYBERWORLD_AUTOPILOT=1 --scene title --guardian 1 --dev onehit,god,wipe,quiet,{story(*BEFORE, CALLING)}'), *CONTINUE[1:]]
# He stands at the act's last exit, and walks out with them: two at the gate, the lab, and back.
HOME = [
    ('until', 'echo=waits', 12000),
    ('until', 'where=town', 3000),
    ('until', "place=Lan's HP", 900),
    ('until', 'other=gate', 900),
    ('until', f'camp={HE_IS_HOME}', 4000),
    ('expect', 'campplace=lab'),
    paged('camp=0'),
    ('until', "place=Lan's HP", 900),
    ('expect', f'storytold={told(HE_IS_HOME):x}'),
]
# His ring, once it is quiet: the words end the visit's
RINGS = [('repeat', 'mash A 60', 'held=none', 20), ('until', 'chat=open', 900), paged('chat=closed', 40), FREE]

MANY = {
    'he-waits-where-they-lost': dict(
        GUARDS="The first endless run lost once the lab knows of the second signal: he has stopped where MegaMan fell, and both are to come home. "
               "The next loss shows the summary alone.",
        NEEDS=NEEDS, START=f'CYBERWORLD_AUTOPILOT=1 {lost(4, *BEFORE)}', STEPS=[
            ('until', f'camp={CALLING}', 14000),
            ('expect', 'campplace=lab'),
            paged('title=summary'),
            ('expect', 'ended=deleted'),
            ('restart', f'CYBERWORLD_AUTOPILOT=1 {lost(4, *BEFORE)}'),
            ('until', f'title=summary|camp={CALLING}', 14000),
            ('expect', 'title=summary'),
        ]),
    'dad-sends-them': dict(
        GUARDS="Dad's word on what is below the Nest comes before the lab has seen him wait. Then he says once who calls from the layer they "
               "lost on, as an endless run begins, and from then on they know.",
        NEEDS=NEEDS, START=lost(2, *BEFORE, CALLING), STEPS=[
            *DELETED,
            *[step for call, seen in ((1, BEFORE), (4, (*BEFORE, CALLING)), (5, (*BEFORE, CALLING))) for step in (
                ('restart', f'--scene town --seed 3 --setup endless --dev {story(*seen)}'),
                ('until', 'chat=open', 1500), ('expect', f'storycall={call}'))],
            ('expect', f'storytold={told(CALLED) | 1:x}'),
        ]),
    'helped': dict(
        GUARDS="MegaMan sends him HP on the layer of the loss. He waits at that act's exit, lands behind MegaMan at Lan's HP and is seen at the "
               "lab, once.",
        NEEDS=NEEDS, START=lost(2, *BEFORE, CALLING), STEPS=[
            *DELETED,
            ('restart', dive(2, *BEFORE, CALLING)), *OFFER, *GIVE, *ARRIVE,
            *GOES_ON, *HOME,
            ('expect', 'other=helped'),
            ('expect', 'otherhp=100 25'),
            ('expect', 'othercalls=0'),
        ]),
    'left': dict(
        GUARDS="MegaMan sends him nothing, the core takes him, and he stands where the next guardian would have: beaten, he waits at the exit and "
               "comes home all the same.",
        NEEDS=NEEDS, START=lost(4, *BEFORE, CALLING).replace('fragile', 'hp=1000/1'), STEPS=[
            *with_story(ambush(True)['STEPS'][:-11], *BEFORE, CALLING),   # (without its own way on)
            *GOES_ON, ('expect', 'rescue=freed'), *HOME,
            ('expect', 'other=left'),
            ('expect', 'otherhp=100 0'),
        ]),
    'seen-at-the-lab-after-a-quit': dict(
        GUARDS="The game quit while the lab has him for the first time: it is told again as the game goes on, and he is home after it.",
        NEEDS=NEEDS, START=in_the_hp(HELPED, 3, *BEFORE, CALLING), STEPS=[
            ('expect', 'other=gate'),
            ('repeat', 'mash A 60', f'camp={HE_IS_HOME}', 20),
            ('do', 'wait 200'),
            ('restart', f'--scene title --dev otherhome={HELPED},{story(*BEFORE, CALLING)}'), *CONTINUE[1:-1],
            ('until', f'camp={HE_IS_HOME}', 2400), ('expect', 'other=gate'), paged('camp=0'),
            ('until', "place=Lan's HP", 900), ('expect', 'other=helped'),
        ]),
    'he-calls': dict(
        GUARDS="Living at the lab he calls them at Lan's HP, once a run, the next call in the next run.",
        NEEDS=NEEDS, START=in_the_hp(HELPED, 3, *AT_THE_LAB, *LATER), STEPS=[
            *RINGS, ('expect', 'othercalls=1'),
            ('do', 'wait 400'), ('expect', 'chat=closed'), ('expect', 'othercalls=1'),
            ('restart', in_the_hp(HELPED, 5, *AT_THE_LAB, *LATER)),
            *RINGS, ('expect', 'othercalls=2'),
        ]),
    'a-fifth-plate': dict(
        GUARDS="Dad on the phone said both of them: Lan's mother has laid five places the next time he is home for dinner, once.",
        NEEDS=NEEDS, START=f'CYBERWORLD_STATE_POS=1 --scene home --run-depth 10 --seed 3 --setup short --dev otherhome={HELPED},{story(*AT_THE_LAB)}', STEPS=[
            ('repeat', 'mash A 60', 'held=none', 20), *JACK_OUT, *TO_THE_TABLE,
            ('expect', 'dad=home'),
            *asks(4, -80, 1),
            ('expect', 'momasked=0 told 0 dined 1'),
            ('expect', 'momfive=1'),
        ]),
    'not-him': dict(
        GUARDS="With him at the lab the call from the layer of the loss is somebody else's: another light on the face, his own word on it, and "
               "Lan asked whether to send it HP. It is heard for the first time once.",
        NEEDS=NEEDS, START=lost(2, *AT_THE_LAB).replace('fragile', f'fragile,otherhome={HELPED}'), STEPS=[
            *DELETED,
            ('restart', dive(2, *AT_THE_LAB, more=f',otherhome={HELPED}')),
            ('repeat', 'press A; wait 14', 'rescue=offer', 100), ('expect', 'echoface=voice'),
            ('repeat', 'press A; wait 14', 'echoface=copy', 30),
            *OFFER, *GIVE, ('expect', f'storytold={told(VOICE):x}'), *ARRIVE,
            ('do', 'by exit; wait 60'), ('until', 'layer=3', 900), *ARRIVE, ('expect', 'rescue=beyond'),
        ]),
}
