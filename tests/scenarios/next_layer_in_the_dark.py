"""The next layer made in the dark: whichever way MegaMan leaves a layer,
the run goes on to the next only once BN6's fade has the screen black. It
was made as he stepped on the exit pad, the map still up: the picture and
the music stood still for as long as that took, at every layer's end (a
player's "sometimes it lags a tiny bit exploring"; docs/engine/emulation/layer.md,
Leaving a layer). A quit in the fade comes back on the next layer, or on
the way home at the run's last save, and what waits a moment after an
arrival waits from the step on the pad, not from the making: Chaud calls
as MegaMan gets there, not once he has walked off."""

RUN = 'CYBERWORLD_STATE_POS=1 --scene emu --dev quiet'
MIDDLE = f'{RUN} --seed 3 --run-depth 2'      # an act's middle layer
TOLD = MIDDLE.replace('quiet', 'quiet,story=99')   # the same in a run that tells the story (docs/game/unknown-caller.md)
KNOWN = TOLD.replace('99', f'99,storytold={1 << 22}')   # ... and in one that knows whose light it is (camp.h's CAMP_DOOR)
RACED = f'{RUN} --seed 3 --run-depth 1'       # the one before it, whose exit leads to Chaud's first call
# (act 2's first layer: its exit pad forks; Liberation and the Glitch layer off, so its second row is the Undernet's)
FORK = f'{RUN} --seed 4 --run-depth 4 --setup endless,0,0,0,0,5'
HOME = 'CYBERWORLD_STATE_POS=1 --scene home --run-depth 7 --seed 3 --dev quiet'
# (act 1's guardian, felled at a hit by the autopilot, which then takes his data and walks to his exit)
ACT_END = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet'

PAGED = ('repeat', 'press A; wait 30', 'held=none', 30)
ARRIVE = [('do', 'wait 240'), PAGED, ('do', 'wait 30'), PAGED, ('expect', 'screen=map')]
PANEL = [('do', 'by exit; wait 2'), ('until', 'ways=up', 300)]
TAKE = [('until', 'wayready=yes', 200), ('repeat', 'press A; wait 2', 'leaving!=no', 60)]

# (looked at every two frames: the black lasts some twenty, and an until looks every sixty)
IN_THE_DARK = [
    ('expect', 'leaving=fade'),
    ('expect', 'fade<100%'),
    ('repeat', 'wait 2', 'leaving=made', 60),
    ('expect', 'fade=100%'),
]
ARRIVED = [('until', 'leaving=no', 600), ('expect', 'fade=0%'), ('expect', 'screen=map')]
HOMEWARD = [('until', 'exitpad=open', 9000), ('repeat', 'wait 4', 'leaving!=no', 600), ('expect', 'leaving=home'), ('expect', 'where=layer')]

MANY = {
    'exit-pad': dict(START=MIDDLE, STEPS=ARRIVE + [
        ('expect', 'layer=2'),
        ('do', 'by exit'),
        ('repeat', 'wait 1', 'leaving!=no', 30),
        ('expect', 'leaving=fade'),
        ('expect', 'layer=2'),
        *IN_THE_DARK,
        ('expect', 'layer=3'),
        *ARRIVED,
        ('expect', 'layer=3'),
    ]),
    'a-light-on-the-pad': dict(NEEDS=('bn4', 'bn5'), START=TOLD, STEPS=ARRIVE + [
        ('do', 'by exit'),
        ('repeat', 'wait 1', 'leaving!=no', 30),
        ('expect', 'padlight=none'),
        ('repeat', 'wait 1', 'padlight=comes', 60),
        ('expect', 'leaving=fade'),
        ('expect', 'fade<100%'),
        ('repeat', 'wait 1', 'padlight=there', 60),
        ('expect', 'leaving=fade'),
        ('repeat', 'wait 2', 'leaving=made', 60),
        ('expect', 'padlight=there'),        # (it stands in the dark the next layer is made in)
        ('repeat', 'wait 1', 'padlight=drops', 60),
        ('expect', 'fade=100%'),
        ('repeat', 'wait 1', 'fade<100%', 60),
        ('expect', 'padlight=none'),         # (and is gone before he is seen again)
        *ARRIVED,
        ('expect', 'layer=3'),
    ]),
    'the-light-in-time': dict(NEEDS=('bn4', 'bn5'), START=KNOWN, STEPS=ARRIVE + [
        ('do', 'by exit'),
        ('repeat', 'wait 1', 'leaving!=no', 30),
        ('repeat', 'wait 1', 'padlight=comes', 3),
        ('repeat', 'wait 1', 'padlight=there', 11),
        ('expect', 'fade<100%'),
        *IN_THE_DARK,
        ('expect', 'padlight=there'),
        *ARRIVED,
        ('expect', 'layer=3'),
    ]),
    'call-on-arrival': dict(START=RACED, STEPS=ARRIVE + [
        ('expect', 'layer=1'),
        ('do', 'by exit'),
        ('repeat', 'wait 1', 'leaving!=no', 30),
        ('repeat', 'wait 2', 'leaving=made', 60),
        ('repeat', 'wait 2', 'leaving=no', 60),
        ('repeat', 'wait 1', 'held=none', 60),
        ('expect', 'layer=2'),
        ('expect', 'chat=closed'),
        ('repeat', 'wait 2', 'chat=open', 7),     # (6 frames on; 26 where they were counted from the making)
    ]),
    'side-layer': dict(START=FORK, STEPS=ARRIVE + PANEL + [
        ('do', 'press DOWN; wait 10'),
        ('expect', 'wayrow=1'),
        *TAKE,
        ('expect', 'layer=4'),
        ('expect', 'sidelayer=none'),
        *IN_THE_DARK,
        ('expect', 'layer=5'),
        ('expect', 'sidelayer=undernet'),
        *ARRIVED,
    ]),
    'out-of-lans-hp': dict(START=HOME, STEPS=[
        ('until', 'chat=open', 900),
        ('repeat', 'mash A 60', 'chat=closed', 20),
        ('until', 'held=none', 600),
        ('do', 'place 267 0 1; wait 10; hold UP+RIGHT 25'),
        ('until', 'ways=up', 300),
        *TAKE,
        ('expect', "place=Lan's HP"),
        *IN_THE_DARK,
        ('until', 'where=layer', 900),
        ('expect', 'layer=7'),
        *ARRIVED,
    ]),
    'act-end': dict(START=ACT_END, STEPS=HOMEWARD + [
        ('expect', 'fade<100%'),
        ('repeat', 'wait 2', 'leaving!=home', 60),
        ('expect', 'fade=100%'),
        ('expect', 'where=town'),
        ('until', "place=Lan's HP", 600),
        ('until', 'fade=0%', 300),
    ]),
    'quit-on-the-way-home': dict(START=ACT_END, STEPS=HOMEWARD + [      # (nothing new kept: the last save, his data still to take)
        ('keep', 'layer area zenny'),
        ('restart', '--scene title --dev quiet'),
        ('repeat', 'press START; wait 40', 'title=menu'),
        ('expect', 'cursor=continue'),
        ('repeat', 'press A; wait 40', 'scene=emu'),
        ('until', 'screen=map', 2400),
        ('same', 'layer area zenny'),
        ('expect', 'guardian~beaten'),
        ('expect', 'exitpad=shut'),
    ]),
    'quit-in-the-fade': dict(START=MIDDLE, STEPS=ARRIVE + [
        ('keep', 'zenny chips'),
        ('do', 'by exit'),
        ('repeat', 'wait 1', 'leaving!=no', 30),
        ('expect', 'leaving=fade'),
        ('expect', 'layer=2'),
        ('restart', '--scene title --dev quiet'),
        ('repeat', 'press START; wait 40', 'title=menu'),
        ('expect', 'cursor=continue'),
        ('repeat', 'press A; wait 40', 'scene=emu'),
        ('until', 'screen=map', 2400),
        ('expect', 'layer=3'),
        ('same', 'zenny chips'),
    ]),
}
