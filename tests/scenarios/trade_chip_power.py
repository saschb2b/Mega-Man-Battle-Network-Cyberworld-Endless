"""The power on Trade Central's cards (docs/online/trade-central.md, The two
screens) is what BN6's own card in the PET shows for the chip. Two players
traded on the Net Square and NumbrBl N's card read 1021: a chip's record
holds 1000 and up where BN6 computes the power, the number of its routine
and not a damage, and the card printed it as it stood
(docs/multirom/chips-code.md, A chip's power on a card). The deal's two cards, the
spares list's, and every chip's against BN6's own routine for it, run in the
game (`trade powers`, src/dev/power_check.c)."""
import cw_routes

TOWN = [('do', cw_routes.ROOM), ('expect', 'screen=town')]


def deal(mine, theirs):
    """The chip trade of two chips (id, code, power), each card's power read, and the screen closed again."""
    return [
        ('do', f'trade deal {mine[0]} {mine[1]} {theirs[0]} {theirs[1]}; wait 20'),
        ('expect', 'tradescreen=deal'),
        ('expect', f'givepower={mine[2]}'),
        ('expect', f'getpower={theirs[2]}'),
        ('do', 'press B; wait 20'),
    ]


START = '--scene town --seed 2'
MANY = {
    'deal': dict(
        GUARDS="NumbrBl N's card in the chip trade read 1021: BN6's says ???, an SP's its Navi's, AreaGrab's none",
        START=START, NEEDS=('bn5', 'bn4'),
        STEPS=TOWN
        + deal((140, 9, '220'), (138, 13, '???'))      # JustcOne J for NumbrBl N, as reported
        + deal((226, 1, '190'), (229, 7, '160'))       # ProtoMnSP B for HeatManSP H, neither Navi deleted yet
        + deal((163, 26, 'none'), (160, 16, 'none'))   # AreaGrab * (its record's 10 is none BN6 shows) for Recov200 Q
        + deal((516, 2, '80'), (683, 11, '???'))),     # BN5's CosmoMnSP C for BN4's NumbrBl1 L
    'spares': dict(
        GUARDS="The spares list's card says the same powers",
        START=START, NEEDS=('bn5', 'bn4'),
        STEPS=TOWN + [
            ('do', 'chip 138 N 1; chip 226 B 1; chip 163 * 1; chip 1 A 1; wait 8; trade list; wait 20'),
            ('expect', 'tradescreen=list'),
            ('repeat', 'press DOWN; wait 4', 'listchip=138N', 8),
            ('expect', 'listpower=???'),
            ('repeat', 'press DOWN; wait 4', 'listchip=226B', 8),
            ('expect', 'listpower=190'),
            ('repeat', 'press DOWN; wait 4', 'listchip=163*', 8),
            ('expect', 'listpower=none'),
        ]),
    'every-chip': dict(
        GUARDS="Every chip's card against BN6's own reading of its power, run in the game for each id",
        START=START, NEEDS=('bn5', 'bn4'),
        STEPS=TOWN + [
            ('do', 'trade powers; wait 10'),
            ('expect', 'powerschecked>1000'),
            ('expect', 'powerswrong=0'),
        ]),
}
