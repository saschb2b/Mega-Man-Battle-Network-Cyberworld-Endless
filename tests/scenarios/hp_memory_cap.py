"""HPMemory's soft cap on max HP (issue 934, the owner's call of 29 November
2026, hid past it on the owner's call of the same day): BN6 counts HPMemory
into MaxBaseHP up to 1000 and no further. At the cap a gift counts for
nothing, the Net Dealer's HPMemory row is not on his list (so zenny is not
taken for it), and the reward pick offers its other choices. Below the cap
an HPMemory still counts 20. Issue 967: at the cap a guardian's Guardian
Data skips HPMemory and MegaMan recovers at home. Rich Mystery Data that held one
holds a chip three tiers up, and the NetBattler's vow pays zenny in place
of its two, through a quit and CONTINUE at home too."""

# (an act's first layer as layer_data.py starts it; the gifts come from the
# dev talks at the frames named, once no chat is open)
LAYER = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 3 --run-depth 2 --dev quiet'
ARRIVE = [
    ('do', 'wait 150; mash A 300; wait 20'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('until', 'screen=map', 600),
    ('expect', 'held=none'),
]
# (seed 13's fifth layer: a rich Mystery Data that rolled an HPMemory)
RICH = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 13 --run-depth 5 --dev quiet'
OPEN_RICH = [
    ('do', 'by rich; wait 10'),
    ('repeat', 'press A; wait 30', 'chat=open', 4),
    ('repeat', 'press A; wait 30', 'chat=closed', 20),
    ('until', 'held=none', 600),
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
    # a rich Mystery Data below the cap holds its HPMemory, and it counts 20
    'rich-below-cap': dict(START=RICH, STEPS=ARRIVE + [
        ('expect', 'hpcap=off'),
        ('expect', 'richdata=hpmemory'),
        ('keep', 'hp'),
    ] + OPEN_RICH + [
        ('expect', 'richdata=taken'),
        ('expect', 'hp=120/120'),                # (100 and its 20)
    ]),
    # at the cap it holds a chip in its place (issue 967), and max HP stays 1000
    'rich-at-cap': dict(START=RICH + ' --talk hpmemory45:300', STEPS=ARRIVE + [
        ('until', 'hp=1000/1000', 1200),
        ('until', 'hpcap=on', 60),
        ('expect', 'richdata~kind 1 '),
        ('keep', 'chips'),
    ] + OPEN_RICH + [
        ('moved', 'chips', 1),
        ('expect', 'richdata=taken'),
        ('expect', 'hp=1000/1000'),
    ]),
    'guardian-heals-at-home': dict(
        GUARDS="At the base HP cap, leave the crystal hurt. The greeting ends with a full heal, saved at home.",
        START='CYBERWORLD_AUTOPILOT=weak --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet,hp=1000/690',
        STEPS=[
            ('until', 'guardian=HeatMan beaten', 6000),
            ('expect', 'hp=690/1000'),
            ('until', 'screen=reward-pick', 2500),
            ('expect', 'hp=690/1000'),
            ('until', 'exitpad=open', 1500),
            ('expect', 'hp=690/1000'),
            ('until', "place=Lan's HP", 1200),
            ('expect', 'hp=690/1000'),
            ('until', 'hp=1000/1000', 900),
            ('expect', 'talk=none'),
            ('do', 'wait 18'),
            ('restart', '--scene title'),
            ('repeat', 'press START; wait 40', 'title=menu'),
            ('repeat', 'press A; wait 40', 'scene=emu'),
            ('until', "place=Lan's HP", 1200),
            ('repeat', 'mash A 60', 'held=none', 20),
            ('expect', 'hp=1000/1000'),
            ('expect', 'healing=0 tick 0'),
        ]),
    'dare-after-rebuild': dict(
        GUARDS="At 1000 HP, the request through layer 25 quotes the same cash as Tiny Samples. The dealer's HP markup cannot inflate it.",
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 4 --run-depth 22 --guardian 1 --dev onehit,quiet --talk hpmemory45:300',
        STEPS=[
            ('until', 'where=town', 9000),
            ('until', 'chat=open', 900),
            ('until', 'held=none', 900),
            ('restart', '--scene title'),
            ('repeat', 'press START; wait 40', 'title=menu'),
            ('repeat', 'press A; wait 40', 'scene=emu'),
            ('until', "place=Lan's HP", 1200),
            ('repeat', 'mash A 60', 'held=none', 20),
            ('expect', 'hp=1000/1000'),
            ('do', 'place -112 -98 7; wait 10'),
            ('repeat', 'press A; wait 30', 'screen=requests', 15),
            ('expect', 'post=1/3 vow'), ('expect', 'pay=1500 Zenny'),
            ('do', 'press UP; wait 10'),
            ('expect', 'post=3/3 pick'), ('expect', 'pay=1500 Zenny'),
        ]),
    # The guardian's draft at the cap, then home, a quit and CONTINUE there.
    # The vow's two HPMemory pay out as zenny.
    'guardian-vow-at-cap': dict(
        START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet,job=5,jobstate=2 --talk hpmemory45:300',
        STEPS=[
            ('until', 'hp=1000/1000', 1500),
            ('expect', 'hpcap=on'),
            ('until', 'guardian=HeatMan beaten', 9000),
            ('until', 'screen=reward-pick', 3000),
            ('expect', 'pick=draft'),
            ('expect', 'hp=1000/1000'),
            ('until', 'where=town', 3000),
            ('until', 'chat=open', 900),            # Lan's HP's arrival words ...
            ('until', 'held=none', 900),            # ... paged, MegaMan free: the run saved there
            ('expect', 'request~vow done'),
            ('restart', '--scene title'),           # (no autopilot from here)
            ('repeat', 'press START; wait 40', 'title=menu'),
            ('repeat', 'press A; wait 40', 'scene=emu'),
            ('until', "place=Lan's HP", 1200),
            ('repeat', 'mash A 60', 'held=none', 20),
            ('expect', 'hp=1000/1000'),
            ('keep', 'zenny'),
            ('do', 'place -112 -98 7; wait 10; press A; wait 30'),   # the courier, from below him
            ('expect', 'chat=open'),
            ('repeat', 'press A; wait 20', 'chat=closed', 40),
            ('until', 'held=none', 600),
            ('expect', 'request=none held 0 settled 1'),
            ('moved', 'zenny', 500),                 # the accepted act's cash rate even after reaching the cap and continuing
        ]),
}
