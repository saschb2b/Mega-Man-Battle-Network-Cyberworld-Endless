"""Buy a healing SubChip and use it in the PET. The Net Dealer sells
one heal, even after a save. The smallest keeps its opening 50 HP and
scales with max HP. Cancelling and full HP keep the item."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from home_save import ARRIVED, CONTINUE, HOME, SAVE, TO_ASTER  # noqa: E402
from layer_keepers import ARRIVE, BUY, leave  # noqa: E402


def layer(maximum, hp, seed=3, depth=2):
    return f'CYBERWORLD_STATE_POS=1 --scene emu --seed {seed} --run-depth {depth} --dev quiet,hp={maximum}/{hp},zenny=6000'


def counter(home=False):
    return [
        ('do', ('place -4 -36 7' if home else 'by shop') + '; wait 10'),
        ('repeat', 'press A; wait 30', 'screen=shop'),
        ('do', 'wait 105'),
    ]


def buy(price):
    return [
        ('repeat', 'press DOWN; wait 14', f'price={price}', 8),
        ('expect', 'stock=1'),
        ('keep', 'price zenny shoprows'),
        ('do', BUY),
    ]


def pet(row):
    return leave() + [
        ('moved', 'zenny', '-price'),
        ('do', 'press START; wait 40; press DOWN; wait 10; press A; wait 65' + '; press DOWN; wait 14' * row),
        ('expect', 'screen=subchip'),
    ]


def use(hp):
    return [
        ('repeat', 'press A; wait 40', 'choice=1/2'),
        ('do', 'press A; wait 6'),
        ('repeat', 'wait 10; press A; wait 60', f'hp={hp}', 6),      # (a box counts its options while it still types them)
        ('repeat', 'wait 60; press A; wait 60', 'chat=closed', 6),   # (one is taken away as its words close)
        ('expect', f'hp={hp}'),
        ('expect', 'subchips~minienrg 0 fullenrg 0'),
        ('expect', 'halfenrg=0'),
    ]


OPEN = ARRIVE + [('until', 'frame>=650', 700)] + counter()
SMALL = OPEN + buy(100) + [('expect', 'subchips~minienrg 1')] + pet(0)
MANY = {
    'first-layer-hp': dict(START=layer(100, 30), STEPS=SMALL + use('80/100')),
    'quarter': dict(START=layer(1000, 400), STEPS=SMALL + [
        ('repeat', 'press A; wait 40', 'choice=1/2'),
        ('do', 'press B; wait 60'),
        ('expect', 'hp=400/1000'),
        ('expect', 'subchips~minienrg 1'),
    ] + use('650/1000')),
    'nearly-full': dict(START=layer(1000, 979), STEPS=SMALL + use('1000/1000')),
    'already-full': dict(START=layer(1000, 1000), STEPS=SMALL + [
        ('do', 'press A; wait 65; press A; wait 80'),
        ('expect', 'hp=1000/1000'),
        ('expect', 'subchips~minienrg 1'),
    ]),
    'half': dict(START=layer(1501, 400, 7, 5), STEPS=OPEN + buy(600) + [
        ('expect', 'halfenrg=1'),
        ('moved', 'shoprows', -2),
    ] + pet(1) + use('1150/1501')),
    'full': dict(START=layer(1000, 400, 1, 5), STEPS=OPEN + buy(1200) + [
        ('expect', 'subchips~fullenrg 1'),
        ('moved', 'shoprows', -2),
    ] + pet(2) + use('1000/1000')),
    'dealer-sale': dict(START=layer(600, 150, 7, 5), STEPS=OPEN + buy(600) + [
        ('expect', 'halfenrg=1'),
        ('moved', 'shoprows', -2),
    ] + leave() + SAVE + [
        ('restart', 'CYBERWORLD_STATE_POS=1 --scene title'),
        ('repeat', 'press START; wait 40', 'title=menu'),
        ('expect', 'cursor=continue'),
        ('repeat', 'press A; wait 40', 'scene=emu'),
        ('until', 'screen=map', 1200),
        ('until', 'held=none', 600),
        ('expect', 'halfenrg=1'),
        ('expect', 'zenny=5400'),
    ] + counter() + [
        ('moved', 'shoprows', -2),
    # Buy HPMemory after the heal. The extra 20 HP takes MegaMan to
    # 170/620, so his saved half restores 310 HP instead of 300.
    ] + buy(1200) + pet(1) + [('expect', 'hp=170/620')] + use('480/620')),
    'half-hidden': dict(START=layer(100, 30, 7, 5), STEPS=OPEN + [
        ('repeat', 'press DOWN; wait 14', 'price=300', 8),
        ('do', 'press DOWN; wait 14'),
        ('expect', 'price=300'),
    ]),
    'aster-sale': dict(START=HOME + ',hp=600/150', STEPS=ARRIVED + TO_ASTER + counter(True) + buy(800) + [
        ('expect', 'halfenrg=1'),
        ('moved', 'shoprows', -3),
        ('repeat', 'press B; wait 40', 'choice=1/2'),
        ('do', 'press A; wait 40'),
        ('until', 'screen=town', 600), ('until', 'held=none', 600),
    ] + SAVE + CONTINUE + counter(True) + [
        ('expect', 'halfenrg=1'),
        ('expect', 'zenny=19200'),
        ('moved', 'shoprows', -3),
    ]),
}
