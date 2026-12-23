"""The way on from a layer: a run's first words on it and MegaMan free
after them, the exit pad shut until the layer's first battle and then down
to the next layer, shut again on a guardian's, and an act's fork at its
first layer's exit pad (docs/game/ways-on.md): the pad opens the ROUTE
panel, B leaves it and the pad asks again when stepped on anew, its first
row is the act's second layer, its second the Undernet's layer in that
layer's place, and either way's exit leads to the guardian's layer."""

RUN = 'CYBERWORLD_STATE_POS=1 --scene emu --dev quiet'
MIDDLE = f'{RUN} --seed 3 --run-depth 2'      # an act's middle layer
LAST = f'{RUN} --seed 3 --run-depth 3'        # ... its last, the guardian's
# (act 2's first layer: its exit pad forks; Liberation and the Glitch layer off, so its second row is the Undernet's)
FORK = f'{RUN} --seed 4 --run-depth 4 --setup endless,0,0,0,0,5'

PAGED = ('repeat', 'press A; wait 30', 'held=none', 30)         # a chat's boxes to its end, MegaMan free again
# (a layer arrived on: its words, where it has any, an A a box, and MegaMan free on its map)
ARRIVE = [('do', 'wait 240'), PAGED, ('do', 'wait 30'), PAGED, ('expect', 'screen=map')]

# (the exit pad of a layer that forks, stepped on: the ROUTE panel up)
PANEL = [('do', 'by exit; wait 2'), ('until', 'ways=up', 300), ('expect', 'waykinds=line undernet'), ('expect', 'wayrow=0')]
# (A once the panel takes one: a way is never taken by a press from before it opened)
TAKE = [('until', 'wayready=yes', 200), ('repeat', 'press A; wait 30', 'ways=none', 10)]

MANY = {
    # a run's first words on a layer begin by themselves and end with MegaMan free on its map
    'arrival-words': dict(START=MIDDLE, STEPS=[
        ('expect', 'layer=2'),
        ('until', 'talk=director', 600),
        PAGED,
        ('expect', 'talk=none'),
        ('expect', 'screen=map'),
    ]),
    # the battle floor: a layer's exit pad is shut until its first battle is fought (the autopilot walks and fights)
    'exit-pad-opens-after-a-battle': dict(START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 2', STEPS=[
        ('until', 'doing=map', 600),
        ('expect', 'exitpad=shut'),
        ('until', 'screen=battle', 8000),
        ('expect', 'exitpad=shut'),
        # (looked at more often than an until does: from a battle beside the pad the autopilot is down it soon after)
        ('repeat', 'wait 20', 'exitpad=open', 400),
        ('expect', 'layer=2'),
    ]),
    # the exit pad, stepped on: the next layer, its own arrival's words, and on a guardian's layer the pad shut
    'exit-pad-leads-down': dict(START=MIDDLE, STEPS=ARRIVE + [
        ('keep', 'area'), ('expect', 'exitlink=net'),
        ('do', 'by exit; wait 2'),
        ('until', 'layer=3', 600),
        *ARRIVE,
        ('same', 'area'),
        ('expect', 'guardian~waiting'),
        ('expect', 'exitlink=home'), ('expect', 'exitpad=shut'),
    ]),
    # ... shut while the guardian stands: stepped on, it leads nowhere
    'exit-pad-shut-before-the-guardian': dict(START=LAST, STEPS=ARRIVE + [
        ('expect', 'exitpad=shut'),
        ('do', 'by exit; wait 240'),
        ('repeat', 'press A; wait 30', 'held=none', 30),
        ('expect', 'layer=3'),
        ('expect', 'doing=map'),
    ]),
    # a fork: the exit pad asks; B leaves the panel and the layer stands; stepped on anew it asks again
    'fork-pad-asks': dict(START=FORK, STEPS=ARRIVE + PANEL + [
        ('expect', 'screen=route'),
        ('expect', 'exitpad=shut'),
        ('do', 'press B; wait 60'),
        ('expect', 'ways=none'),
        ('expect', 'layer=4'),
        ('expect', 'held=none'),
        ('do', 'wait 200'),
        ('expect', 'ways=none'),                                # not again while he stands on it
        ('do', 'by exitside; wait 30'),
    ] + PANEL),
    # ... its first row, the act's second layer as it is
    'fork-exit-way': dict(START=FORK, STEPS=ARRIVE + [('keep', 'area')] + PANEL + TAKE + [
        ('until', 'layer=5', 600),
        *ARRIVE,
        ('same', 'area'),
        ('expect', 'sidelayer=none'),
    ]),
    # ... an A held from before the panel takes nothing
    'fork-held-a-takes-nothing': dict(START=FORK, STEPS=ARRIVE + [
        ('do', 'by exit; hold A 200'),
        ('expect', 'ways=up'),
        ('expect', 'layer=4'),
    ]),
    # ... its second row: an Undernet layer in the second layer's place, and its exit leads to the guardian's layer
    'fork-undernet-in-its-place': dict(START=FORK, STEPS=ARRIVE + [('keep', 'area')] + PANEL + [
        ('do', 'press DOWN; wait 10'),
        ('expect', 'wayrow=1'),
        ('expect', 'wayto=Undernet'),
    ] + TAKE + [
        ('until', 'area=the Undernet', 900),
        *ARRIVE,
        ('expect', 'layer=5'),
        ('expect', 'sidelayer=undernet'),
        ('expect', 'exitlink=net'),
        ('do', 'by return; wait 2'),                            # a side layer's pad out
        ('until', 'layer=6', 600),
        *ARRIVE,
        ('same', 'area'),
        ('expect', 'guardian~waiting'),
    ]),
    # ... a dark layer in the second layer's place, where the act offers one (seed 7's act 2): its row taken, its board
    'fork-dark-in-its-place': dict(START=f'{RUN} --seed 7 --run-depth 4', STEPS=ARRIVE + [
        ('do', 'by exit; wait 2'), ('until', 'ways=up', 300),
        ('expect', 'waykinds=line dark'),
        ('expect', 'wayrow=0'),                                 # the cursor never starts on the risked way
        ('do', 'press DOWN; wait 10'),
    ] + TAKE + [
        ('until', 'layer=5', 900),
        ('until', 'board=talk', 1200),
        ('expect', 'sidelayer=none'),
    ]),
    # ... and its first row leaves the act's second layer plain
    'fork-dark-left': dict(START=f'{RUN} --seed 7 --run-depth 4', STEPS=ARRIVE + [
        ('do', 'by exit; wait 2'), ('until', 'ways=up', 300),
    ] + TAKE + [
        ('until', 'layer=5', 900),
        *ARRIVE,
        ('expect', 'board=none'),
    ]),
    # ... a way taken is shown before the screen closes: its row and its line lit, the game still held, then the
    # screen shut by itself and the Undernet's layer's card answering its row (docs/game/ways-on.md, The way taken)
    'way-taken-shown': dict(START=FORK, STEPS=ARRIVE + PANEL + [
        ('do', 'press DOWN; wait 10'), ('until', 'wayready=yes', 200),
        ('do', 'press A; wait 12'),
        ('expect', 'ways=up'), ('expect', 'waygoing=yes'), ('expect', 'wayready=no'), ('expect', 'layer=4'),
        ('do', 'press B; wait 4'), ('expect', 'ways=up'),      # taken: B leaves it no more
        ('until', 'ways=none', 80),
        ('until', 'layer=5', 900), ('expect', 'sidelayer=undernet'),
        ('until', 'card=area', 600), ('expect', 'cardsays~Act 2'), ('expect', 'cardsays~Tough viruses,better data'),
    ]),
    # ... and a second A cuts it short
    'way-taken-cut-short': dict(START=FORK, STEPS=ARRIVE + PANEL + [
        ('until', 'wayready=yes', 200),
        ('do', 'press A; wait 10'), ('expect', 'waygoing=yes'),
        ('do', 'press A; wait 3'), ('expect', 'ways=none'),
        ('until', 'layer=5', 900), ('expect', 'sidelayer=none'),
    ]),
    # ... an act's second layer forks no more: its exit pad leads down unasked
    'second-layer-has-one-way': dict(START=f'{RUN} --seed 4 --run-depth 5', STEPS=ARRIVE + [
        ('do', 'by exit; wait 2'),
        ('until', 'layer=6', 600),
    ]),
}
