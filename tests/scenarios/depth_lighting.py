"""Depth lighting in the running game (docs/engine/voxel.md, Where it runs):
what the lit picture shown is of, `lit` in the state, and where BN6's own
stays. ChargeMan's train has a main mode of its own and rode unlit from the
day it came until 25 December 2026; nothing said so. `litours` counts those
the engine draws itself, whose shadow it has."""
import netcafe
from layer_firestorm import ARRIVE
from layer_train import HIS_WORDS, START as TRAIN, TAKEN, TO_THE_PAD

ON = ' --depth-lighting on'
WON = [('until', 'phase=custom', 1500), ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
       ('expect', 'lit=battle'), ('do', 'wipe'), ('until', 'phase=results', 900), ('expect', 'lit=battle'),
       ('repeat', 'press A; wait 40', 'doing=map', 20), ('until', 'held=none', 600), ('expect', 'lit=layer')]

MANY = {
    'layer-and-battle': dict(
        GUARDS="A layer lit, the PET over it BN6's own picture, a battle lit to its results and the layer after it.",
        START='--scene emu --seed 3 --net-biome 0 --dev quiet,god' + ON,
        STEPS=[*ARRIVE, ('expect', 'lit=layer'), ('do', 'press START; wait 60'), ('until', 'screen=pet', 120), ('expect', 'lit=none'),
               ('repeat', 'press B; wait 40', 'screen=map', 6), ('do', 'wait 20'), ('expect', 'lit=layer'),
               ('do', 'foes 01@52'), ('until', 'screen=battle', 600), *WON]),
    'at-home': dict(
        GUARDS="Lan's room, a map without a floor of ours, lit.",
        START='--scene town --seed 2 --dev quiet' + ON,
        STEPS=[('do', 'wait 40; mash A 460; wait 60'), ('until', 'held=none', 900), ('expect', 'lit=map')]),
    'the-train': dict(
        GUARDS="ChargeMan's train lit on its ride, not the pad before it alone.",
        START=TRAIN + ON,
        STEPS=[*TO_THE_PAD, ('expect', 'lit=layer'), *TAKEN, *HIS_WORDS, ('do', 'hold ASKED 60'), ('expect', 'lit=train')]),
    'the-rescue': dict(
        GUARDS="GutsMan, the lost Navi and her viruses have the light's shadow on the layer, and GutsMan alone as he swings into the battle.",
        START=netcafe.rescue(4, 7, 'hp=100/100') + ',friends=6' + ON, NEEDS=('bn4',),
        STEPS=[*netcafe.FOUND, ('expect', 'lit=layer'), ('expect', 'litours=4'), *netcafe.ALARM, *netcafe.fight(1),
               ('expect', 'lit=battle'), ('expect', 'litours=0'), ('do', 'press START; wait 10; press A; wait 140'),
               ('expect', 'lit=battle'), ('expect', 'litours=1'), ('do', 'wait 80'), ('expect', 'litours=0')]),
}
