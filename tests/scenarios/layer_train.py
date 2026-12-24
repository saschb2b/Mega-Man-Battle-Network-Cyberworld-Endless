"""ChargeMan's train (docs/game/field-games.md, The train): the ROUTE
panel's third row at the exit of an act's first layer, BN6's own ride with
a course from the run's seed, past the act's second layer to its guardian's.
ASKED in a step is the keys of a driver who knows the course."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from layer_firestorm import ARRIVE  # noqa: E402

START = '--scene emu --run-depth 4 --seed 2 --dev quiet,train=1'
TO_THE_PAD = [*ARRIVE, ('expect', 'train=waits'), ('do', 'by exit; wait 60'), ('until', 'ways=up', 300), ('do', 'wait 40')]
TAKEN = [('repeat', 'press DOWN; wait 6', 'wayto=Rescue train', 3), ('do', 'press A'), ('until', 'train=rides', 600)]
# (his words, a page an A, until he hands over the throttle)
HIS_WORDS = [('repeat', 'press A; wait 20', 'trainstep=4 8', 30)]
DRIVEN = [('repeat', 'hold ASKED 60', 'trainstep=4 16', 60)]
OFF = [('repeat', 'press A; wait 30', 'train=none', 30), ('until', 'screen=map', 600)]
AGAIN = [
    ('restart', '--scene title --dev quiet,train=1'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map|screen=route', 2400),
]

MANY = {
    'at-his-board': dict(
        GUARDS='ChargeMan stands before his departure board by the exit: an A has his words, they page to their end, and the pad has his '
               'train as before.',
        START=START,
        STEPS=[
            *ARRIVE, ('do', 'by train; press A'), ('until', 'chat=open', 300), ('repeat', 'press A; wait 30', 'chat=closed', 12),
            ('until', 'held=none', 600), ('expect', 'train=waits'), ('do', 'by exit; wait 60'), ('until', 'ways=up', 300),
            ('expect', 'wayrows=3'),
        ]),
    'to-the-goal': dict(
        GUARDS='Nobody left behind and the wall rammed: four green faces pay in full, the act\'s second layer is passed, HP and folder as '
               'they were, and the guardian\'s layer is played as any other.',
        START=START,
        STEPS=[
            *TO_THE_PAD,
            ('expect', 'wayrows=3'), ('expect', 'wayrow=0'), ('keep', 'hp chips'), ('expect', 'zenny=0'),
            *TAKEN, ('expect', 'leaving=ride'), ('expect', 'layer=4'), *HIS_WORDS,
            *DRIVEN, ('expect', 'trainangry=0'), ('expect', 'trainarrived=1'), *OFF,
            ('expect', 'layer=6'), ('expect', 'zenny=670'), ('same', 'hp chips'), ('until', 'leaving=no', 200),
            *ARRIVE, ('expect', 'screen=map'),
        ]),
    'the-light-first': dict(
        GUARDS='In a run that tells the story the small light comes to the pad and drops after him before the ride\'s picture is up.',
        NEEDS=('bn4', 'bn5'),
        START=START + ',story=99',
        STEPS=[
            *TO_THE_PAD, *TAKEN[:1], ('do', 'press A'), ('repeat', 'wait 1', 'padlight=there', 120),
            ('expect', 'leaving=fade'), ('repeat', 'wait 1', 'padlight=drops', 60), ('expect', 'leaving=fade'),
            ('expect', 'fade=100%'), ('expect', 'train=waits'), ('repeat', 'wait 1', 'leaving=ride', 20),
            ('expect', 'padlight=none'), ('expect', 'fade=100%'), *HIS_WORDS, ('expect', 'padlight=none'),
        ]),
    'thrown-off': dict(
        GUARDS='Nobody at the throttle: four angry faces end the ride, unpaid, on the act\'s second layer as it is.',
        START=START,
        STEPS=[
            *TO_THE_PAD, *TAKEN, *HIS_WORDS,
            ('until', 'trainangry=4', 1500), ('expect', 'trainarrived=0'), *OFF,
            ('expect', 'layer=5'), ('expect', 'zenny=0'), ('until', 'leaving=no', 200),
            *ARRIVE, ('expect', 'screen=map'),
        ]),
    'left-in-mid-ride': dict(
        GUARDS='No quit keeps a ride: a CONTINUE has MegaMan on the pad with the ways up again, the train still there, and it runs.',
        START=START,
        STEPS=[
            *TO_THE_PAD, ('keep', 'hp chips zenny'), *TAKEN, *HIS_WORDS, ('do', 'hold ASKED 400'),
            ('expect', 'quit=checkpoint'), ('expect', 'quitsays~the ride'),
            *AGAIN, ('until', 'ways=up', 600), ('expect', 'layer=4'), ('expect', 'wayrows=3'), ('same', 'hp chips zenny'),
            ('do', 'wait 40'), *TAKEN, *HIS_WORDS, *DRIVEN, ('expect', 'trainangry=0'), *OFF, ('expect', 'layer=6'),
        ]),
    'left-as-it-ends': dict(
        GUARDS='The ride over and its zenny paid, a quit in its last black goes on: the guardian\'s layer after a CONTINUE.',
        START=START,
        STEPS=[
            *TO_THE_PAD, *TAKEN, *HIS_WORDS, *DRIVEN,
            ('repeat', 'press A; wait 30', 'trainstep=8 20', 30), ('repeat', 'wait 1', 'leaving!=ride', 120),
            *AGAIN, ('until', 'screen=map', 600), ('expect', 'layer=6'), ('expect', 'zenny=670'),
        ]),
    'charge-cross': dict(
        GUARDS='ChargeMan\'s own Cross fills the engine in half the frames, and nothing else of the ride is another.',
        START='--scene emu --run-depth 4 --seed 2 --setup endless,0,0,0,5 --dev quiet,train=1',
        STEPS=[
            *TO_THE_PAD, *TAKEN, *HIS_WORDS, ('expect', 'traincharge~of 40'),
            *DRIVEN, ('expect', 'trainangry=0'), *OFF, ('expect', 'layer=6'),
        ]),
    'games-off': dict(
        GUARDS='Area games off in the setup: no train, and the pad\'s two ways.',
        START='--scene emu --run-depth 4 --seed 2 --setup endless,0,0,0,0,128 --dev quiet,train=1',
        STEPS=[*ARRIVE, ('expect', 'train=none'), ('do', 'by exit; wait 60'), ('until', 'ways=up', 300), ('expect', 'wayrows=2')]),
    'later-cycle': dict(
        GUARDS='The second cycle\'s course, the fastest: two walls to ram, the last two boulders deep, and a driver who knows it is through '
               'without an angry face.',
        START='--scene emu --run-depth 23 --seed 5 --dev quiet,god,train=1',
        STEPS=[
            *TO_THE_PAD, ('expect', 'traincourse~tier 2'), *TAKEN, *HIS_WORDS,
            *DRIVEN, ('expect', 'trainangry=0'), *OFF, ('expect', 'layer=25'),
        ]),
    'walked-there': dict(
        GUARDS='The test autopilot walks to the pad, takes the train and drives it: the whole way with keys alone.',
        START='CYBERWORLD_AUTOPILOT=1 CYBERWORLD_AUTOPILOT_ALT=2 ' + START,
        STEPS=[('until', 'train=rides', 20000), ('expect', 'layer=4'), ('until', 'train=none', 4000), ('expect', 'layer=6')]),
}
