"""HPMemory's soft cap on max HP (issue 934, the owner's call of 29 November
2026, hid past it on the owner's call of the same day): BN6 counts HPMemory
into MaxBaseHP up to 1000 and no further. At the cap a gift counts for
nothing, the Net Dealer's HPMemory row is not on his list (so zenny is not
taken for it), and the reward pick offers its other choices. Below the cap
an HPMemory still counts 20."""

# (an act's first layer as layer_data.py starts it; the gifts come from the
# dev talks at the frames named, once no chat is open)
LAYER = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 3 --run-depth 2 --dev quiet'
ARRIVE = [
    ('do', 'wait 150; mash A 300; wait 20'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('until', 'screen=map', 600),
    ('expect', 'held=none'),
]
SHOP = [
    ('do', 'by shop; wait 10'),
    ('repeat', 'press A; wait 30', 'screen=shop'),
    ('do', 'wait 100'),
]
LEAVE = [
    ('repeat', 'press B; wait 40', 'screen=map', 20),   # out of the shop: the price is taken then
    ('until', 'held=none', 600),
]

MANY = {
    # 45 at once (100 + 900 = 1000), then one (cut at the cap), then one more (cut again)
    'gift-at-cap': dict(START=LAYER + ' --talk hpmemory45:300,hpmemory1:900,hpmemory1:1500', STEPS=ARRIVE + [
        ('until', 'hp=1000/1000', 1200),
        ('do', 'wait 1200'),
        ('expect', 'hp=1000/1000'),
    ]),
    # at the cap the dealer lists one row fewer (no HPMemory), and zenny is not taken
    'dealer-at-cap': dict(START=LAYER + ' --talk hpmemory45:300,zenny:310', STEPS=ARRIVE + [
        ('until', 'hp=1000/1000', 1200),
        ('keep', 'zenny'),
        ('do', 'by shop; wait 10'),
        ('repeat', 'press A; wait 30', 'screen=shop'),
        ('do', 'wait 100'),
        ('expect', 'shoprows=7'),
        ('repeat', 'press B; wait 40', 'screen=map', 20),
        ('until', 'held=none', 600),
        ('moved', 'zenny', 0),
        ('expect', 'hp=1000/1000'),
    ]),
    # below the cap the row is on his list, and a bought one counts 20
    'dealer-below-cap': dict(START=LAYER + ' --talk zenny:310', STEPS=ARRIVE + [
        ('keep', 'zenny'),
        ('do', 'by shop; wait 10'),
        ('repeat', 'press A; wait 30', 'screen=shop'),
        ('do', 'wait 100'),
        ('expect', 'shoprows=8'),
        ('repeat', 'press DOWN; wait 10', 'price=800', 12),   # the HPMemory row (800 zenny in act 1)
        ('keep', 'price zenny'),
        ('do', 'press A; wait 40; press A; wait 60; press A; wait 60'),
        ('repeat', 'press B; wait 40', 'screen=map', 20),
        ('until', 'held=none', 600),
        ('moved', 'zenny', '-price'),
        ('until', 'hp=120/120', 600),
    ]),
    # (a guardian's five at the cap are still given and named, and BN6's cap cuts them: docs/game/progression/structure.md)
}
