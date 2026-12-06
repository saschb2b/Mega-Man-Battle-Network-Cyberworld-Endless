"""AsterLand's Order Service asked for stock as its list will show it
(docs/world/home/home-shop.md): BN6's ts_check_shop_stock counted all 320
of its entries' stock, the chips its list leaves out among them (a chip
the Library does not hold), so with none held the clerk opened a list of
no rows. The counter asks the engine's flag of what the list can order
(shop_order_orderable): none held, his sold-out line and no list; one held
(Cannon, as BN6 holds a chip it gives: its flag 0x1E20 + 1), the list of
that one."""

FREE = ('until', 'held=none', 600)
ASTER = [
    ('do', 'place -62 80 3; wait 10; hold DOWN 24'),
    ('until', "place=Lan's House", 600), FREE,
    ('do', 'place -78 55 1; wait 10; hold DOWN 30'),
    ('until', 'place=Central Town', 600), FREE,
    ('do', 'place -156 -40 7; wait 10; hold UP+LEFT 62'),
    ('until', 'place=AsterLand', 600), FREE,
]
# (the clerk; his two services, the cursor on the order)
CLERK = [
    ('do', 'place 23 -40 7; wait 10'),
    ('repeat', 'press A; wait 40', 'choice=1/2', 20),
    ('do', 'wait 30; press A; wait 40'),
]
# (no chip of the order's list held: BN6's three flags of each of its chips cleared, ids 1 to 319)
NONE_HELD = ('do', 'flags 0x1E21 0x1F5F 0; flags 0x2021 0x215F 0; flags 0x2221 0x235F 0; wait 20')

START = 'CYBERWORLD_STATE_POS=1 room --dev zenny=20000'
MANY = {
    'none-held': dict(
        GUARDS="No chip of the order's list held: the clerk says he has nothing, and no list opens.",
        START=START,
        STEPS=ASTER + [
            NONE_HELD,
            ('expect', 'orderable=0'),
            ('expect', 'orderflag=none'),
        ] + CLERK + [
            ('do', 'wait 60'),
            ('expect', 'chat=open'),
            ('expect', 'screen!=shop'),
            ('repeat', 'press A; wait 40', 'chat=closed', 20),
            ('expect', 'screen!=shop'),
        ]),
    'one-held': dict(
        GUARDS="One chip of the order's list held (Cannon): the list opens on its row alone.",
        START=START,
        STEPS=ASTER + [
            NONE_HELD,
            ('do', 'flags 0x1E21 0x1E21 1; wait 20'),
            ('expect', 'orderable>0'),
            ('expect', 'orderflag=some'),
        ] + CLERK + [
            ('repeat', 'press A; wait 40', 'screen=shop', 20),
            ('do', 'wait 100'),
            ('expect', 'shoprows>=1'),
        ]),
}
