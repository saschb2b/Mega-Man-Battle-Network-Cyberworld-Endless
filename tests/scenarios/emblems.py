"""Emblems by play (docs/game/meta/achievements.md): what a battle, a
guardian and Lan's friends bring to the Navi Log. The state names those
nobody has read there yet."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import duty_roll  # noqa: E402
import netcafe  # noqa: E402

ARRIVE = [
    ('do', 'wait 150; mash A 300; wait 20'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('until', 'held=none', 600),
]
# (into the guardian's arena on foot, past MegaMan's last words and the guardian's own)
ARENA = [
    ('do', 'by arena; wait 60; mash A 120; by arena; wait 5; hold AHEAD 90; wait 30'),
    ('repeat', 'mash A 60; wait 30', 'phase=custom', 40), ('do', 'wait 60'),
]
FIGHT = [
    ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
    ('repeat', 'wait 10', 'custom>0', 60),
]
WIN = [('repeat', 'mash B 30', 'phase=results', 30), ('repeat', 'press A; wait 30', 'guardian~beaten', 40)]
CROSS = ('do', 'press UP; wait 30; press A; wait 60')
BEAST = ('do', 'press START; wait 10; press DOWN; wait 10; press A; wait 60')
GUARDIAN = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 3 --run-depth 3 --guardian 1 '


def earned(*names):
    return [('expect', f'emblems~[{name}]') for name in names]


def shoot(after):
    # One Mettaur in his row, one Cannon `after` frames into the fight.
    return [
        ('do', 'foes 01@52'), ('until', 'phase=custom', 1200), ('do', 'wait 90; press A; wait 10; press START; wait 10; press A'),
        ('do', f'wait {after}; press A'), ('until', 'phase=results', 600), ('repeat', 'press A; wait 40', 'doing=map', 20),
    ]


MANY = {
    'round-two': dict(
        GUARDS="GutsMan hears of a loss at the cafe. Then MegaMan beats the same guardian.",
        START=netcafe.MANY['company']['START'], STEPS=netcafe.MANY['company']['STEPS'] + [
            ('expect', 'emblems!~[Round two]'), ('restart', netcafe.FLAG + GUARDIAN + '--dev onehit,god,quiet'),
        ] + ARRIVE + ARENA + FIGHT + WIN + earned('Payback', 'Round two')),
    'voice': dict(
        GUARDS="Roll sings with the Navi who is lost tonight. GutsMan brings the same one home further down that dive.",
        START=duty_roll.dive(1, seed=4), NEEDS=('bn4',), STEPS=duty_roll.MEET + duty_roll.ring() + duty_roll.SING + duty_roll.HOME
        + earned('Every note') + [('restart', netcafe.rescue(4, 7) + ',friends=6')] + netcafe.FOUND + netcafe.ALARM + netcafe.win(1)
        + earned('Nobody left behind', 'Familiar voice')),
    'cross': dict(
        GUARDS="Deleted by HeatMan in one run, he is beaten in a Cross in the next.",
        START='CYBERWORLD_AUTOPILOT=1 ' + GUARDIAN + '--dev fragile,quiet', STEPS=[
            ('until', 'battle=guardian', 4000), ('until', 'scene=title', 8000), ('expect', 'ended=deleted'),
            ('restart', GUARDIAN + '--setup short,0,0,0,2 --dev onehit,god,quiet'),
        ] + ARRIVE + [('expect', 'emblems!~[')] + ARENA + [CROSS] + FIGHT + [('expect', 'form=ElecCross')] + WIN
        + earned('Open the gate', 'Borrowed power', 'Payback')),
    'beast': dict(
        GUARDS="Beast Out finishes a guardian as itself.",
        START=GUARDIAN + '--dev onehit,god,quiet,powers', STEPS=ARRIVE + ARENA + [BEAST] + FIGHT + [('expect', 'form=BeastOut')] + WIN
        + earned('Open the gate', 'Off the leash')
        + [('expect', 'emblems!~[Borrowed power]'), ('expect', 'emblems!~[Payback]')]),
    'count': dict(
        GUARDS="The capsule tells a pinned goal's count as it goes up, on the next deepest layer and not before. A CONTINUE says nothing again.",
        START='--scene emu --seed 3 --run-depth 2 --dev quiet', STEPS=ARRIVE + [
            ('do', 'press START; wait 40; press RIGHT; wait 12; press A; wait 30'), ('expect', 'screen=navi-log'),
            ('do', 'press DOWN; wait 6; press A; wait 10'), ('expect', 'award=Past the shallows'), ('expect', 'pinned=yes'),
            ('expect', 'progress=2/13'), ('do', 'press B; wait 30; press B; wait 120'), ('expect', 'screen=map'),
            ('expect', 'capsule!~goal'), ('do', 'by exit; wait 60'), ('until', 'layer=3', 900),
            ('repeat', 'mash A 20', 'capsulesays=Past the shallows 3/13', 60),
            ('restart', '--scene title --dev quiet'), ('repeat', 'press START; wait 40', 'title=menu'),
            ('repeat', 'press A; wait 40', 'scene=emu'), ('until', 'screen=map', 2400), ('do', 'wait 200'), ('expect', 'capsule!~goal'),
        ]),
    'sync': dict(
        GUARDS="A Mettaur countered as it swings leaves MegaMan in Full Synchro. The same Cannon a little sooner does not.",
        START='--scene emu --seed 1 --run-depth 2 --dev god,quiet,folder=1', STEPS=ARRIVE
        + shoot(200) + [('expect', 'emblems~[Blink]'), ('expect', 'emblems!~[In sync]')] + shoot(270) + earned('In sync')),
}
