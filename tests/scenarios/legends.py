"""The older Net's legends (docs/game/bosses/legends.md): the fork in Lan's
HP before the endless net's act 6, where BN5 dresses the Graveyard as its
Nebula Area (seed 2), holds Nebula Grey's way beside the act's own; taken,
the act's first layer is the Nebula Area's; at the act's end he is fought at
his own HP, above the band (V2 2500), staged as a super boss; and in a SOUL
BN4 run a guardian of the Break kind pays MetlSoul, MetalMan being no
guardian (forms.c, What a guardian pays). BN5's and BN4's ROMs beside BN6's."""

HOME = '--scene home --run-depth 16 --seed 2'
FREE = ('until', 'held=none', 600)
ARRIVED = [('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE]
PAD = 'place 267 0 1; wait 10; hold UP+RIGHT 25'
ON_LAYER = [('until', 'where=layer', 900), ('repeat', 'mash A 60', 'held=none', 30)]

MANY = {
    'fork-offers-the-legend': dict(
        GUARDS="Home before act 6 with the Nebula Area ahead: the ROUTE panel's second row the legend's way, a crown; taken, layer 16 in the Nebula Area.",
        NEEDS=('bn5',),
        START=HOME,
        STEPS=ARRIVED + [
            ('expect', 'portals=on 2 back 2'),
            ('do', PAD), ('until', 'ways=up', 300),
            ('expect', 'waykinds=line legend'),
            ('expect', 'wayto=Nebula Area'),
            ('expect', 'wayrow=0'),                                     # never on the risked way
            ('do', 'press DOWN; wait 150'),
            ('expect', 'wayrow=1'),
            ('until', 'wayready=yes', 200),
            ('repeat', 'press A; wait 30', 'ways=none', 10),
        ] + ON_LAYER + [
            ('expect', 'layer=16'),
        ]),
    'legend-fought-above-the-band': dict(
        GUARDS="Nebula Grey taken (--dev legend=22) at layer 18: his arena's fight at V2 and 2500 HP, never held to act 6's 1200-2000.",
        NEEDS=('bn5',),
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --run-depth 18 --seed 2 --dev legend=22,god',
        STEPS=[
            ('until', 'staging=approach', 20000),
            ('expect', 'vignette=clear'),
            ('repeat', 'wait 5', 'vignette=dark', 50),
            ('until', 'card=grand', 300),
            ('expect', 'vignette=clear'),
            ('expect', 'staging=pose'),
            ('expect', 'camera=arena'),
            ('expect', 'barrier=shut'),
            ('expect', 'met=beside'),
            ('until', 'screen=battle', 2400),
            ('expect', 'guardian~NebulaGrey'),
            ('expect', 'guardianhp=2500'),
            ('expect', 'guardianfought~version 1'),
            ('expect', 'bustingby=boss'),
        ]),
    'soul-bn4-metlsoul-by-kind': dict(
        GUARDS="A SOUL BN4 run's act 1 guardian GroundMan, of the Break kind, beaten: his data pays MetlSoul, the Break kind's BN4 Soul.",
        NEEDS=('bn5', 'bn4'),
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --run-depth 3 --seed 3 --guardian 9 --dev form=3,god,onehit',
        STEPS=[
            ('expect', 'runform=SOUL BN4'),
            ('until', 'guardian~beaten|guardian~done', 20000),
            ('until', 'powers~MetlSoul', 3000),
        ]),
}
