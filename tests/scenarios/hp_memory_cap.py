"""HPMemory past 1000 max HP (issue 934, the owner's call of 29 November 2026):
a run at 1000 max HP that gets HPMemory by the game's gift (a gift of 45
at once takes him from 100 to 1000, one more to 1020, another to 1040) and
by the Net Dealer's sale (a row bought at its price, 20 more) finds the max
counted every time, where BN6 stopped its count at 1000."""

# (an act's first layer as layer_data.py starts it; the gifts come from the
# dev talks at the frames named, once no chat is open)
LAYER = 'CYBERWORLD_STATE_POS=1 --scene emu --seed 3 --run-depth 2 --dev quiet'
ARRIVE = [
    ('do', 'wait 150; mash A 300; wait 20'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('until', 'screen=map', 600),
    ('expect', 'held=none'),
]

MANY = {
    # 45 at once (100 + 900 = 1000), then one (1020), then one more (1040)
    'gift-past-1000': dict(START=LAYER + ' --talk hpmemory45:300,hpmemory1:900,hpmemory1:1500', STEPS=ARRIVE + [
        ('until', 'hp=1000/1000', 1200),
        ('until', 'hp=1020/1020', 1200),
        ('until', 'hp=1040/1040', 1200),
        ('expect', 'hp=1040/1040'),
    ]),
    # the Net Dealer's HPMemory row, bought with zenny: the max up by 20 from 1000
    'dealer-past-1000': dict(START=LAYER + ' --talk hpmemory45:300,zenny:310', STEPS=ARRIVE + [
        ('until', 'hp=1000/1000', 1200),
        ('do', 'by shop; wait 10'),
        ('repeat', 'press A; wait 30', 'screen=shop'),
        ('do', 'wait 100'),
        ('repeat', 'press DOWN; wait 10', 'price=800', 12),                 # the HPMemory row (800 zenny in act 1)
        ('keep', 'price zenny'),
        ('do', 'press A; wait 40; press A; wait 60; press A; wait 60'),     # the row, "Are you sure? > Yes"
        ('repeat', 'press B; wait 40', 'screen=map', 20),                  # out of the shop, as layer_keepers.py's leave(): the price is taken then
        ('until', 'held=none', 600),
        ('moved', 'zenny', '-price'),
        ('until', 'hp=1020/1020', 600),
    ]),
    # a guardian's fight at 1040: his full heal and his five HPMemory (battle_guardian.py's course), max HP never back to 1000
    'guardian-heal-at-1040': dict(START='CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet --talk hpmemory47:60', STEPS=[
        ('until', 'hp=1040/1040', 900),
        ('until', 'card=title', 3000),
        ('until', 'battle=guardian', 2400),
        ('until', 'guardian=HeatMan beaten', 4000),
        ('until', 'hp=1040/1040|hp=1020/1040|hp=1000/1040', 60),  # the fight: max still 1040 (HP whatever the hits left)
        ('until', 'screen=reward-pick', 2000),
        ('until', 'data=taken', 1200),
        ('until', 'hp=1140/1140', 1200),                       # his heal to the max and five HPMemory (+100), counted
    ]),
}
