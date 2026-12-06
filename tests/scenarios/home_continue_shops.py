"""Issue #929: a Net Dealer's list opened with no rows. A CONTINUE at home
put back the shop data its state held, the layer behind the port built
again before it, but wrote neither shop over it as a CONTINUE on a layer
does, so the ROM copy BN6's screen checks the list against held what the
build made and the shop data what the state held; through the portal
with no new layer, the next act's dealer opened on an empty list. Home
after act 2, the PET's Save, CONTINUE, the port, the Net Dealer: his list
has rows."""

FREE = ('until', 'held=none', 600)
PAGED = ('repeat', 'press A; wait 20', 'chat=closed', 40)
ARRIVED = [('until', 'chat=open', 900), ('repeat', 'mash A 60', 'chat=closed', 20), FREE]
SAVE = [
    ('do', 'press START; wait 40; press UP; wait 10; press A; wait 40'),
    ('until', 'chat=open', 600),
    PAGED, FREE,
]
CONTINUE = [
    ('restart', 'CYBERWORLD_STATE_POS=1 --scene title'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', "place=Lan's HP", 1200),
    ('repeat', 'mash A 60', 'held=none', 20),
]
# (MegaMan on the pink pad's middle; through BN6's warp, or the ways' panel on its first, into the layer)
THROUGH = [
    ('do', 'place 194 0 1; wait 10'),
    ('repeat', 'wait 60; press A; wait 40', 'where=layer', 20),
    ('do', 'wait 120'),
    ('repeat', 'mash A 60', 'held=none', 20),
    ('expect', 'layer=7'),
]
SHOP = [
    ('do', 'by shop; wait 10'),
    ('repeat', 'press A; wait 30', 'screen=shop'),
    ('do', 'wait 100'),
    ('expect', 'shoprows>=1'),
]

START = 'CYBERWORLD_STATE_POS=1 --scene home --run-depth 7 --seed 3 --dev zenny=20000'
MANY = {
    'dealer-after-a-continue-at-home': dict(START=START, STEPS=ARRIVED + SAVE + CONTINUE + THROUGH + SHOP),
}
