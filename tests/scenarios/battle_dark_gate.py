"""BN5's chips that wait for the dark, in a run's battle: a Navi's DS chip
is used up for nothing until a dark power has run, whichever net's it is
(docs/game/meta/darkchips.md, Dark victories; docs/multirom/souls.md,
BN5's dark gate). ColonlDS alone; after BN6's DrkRecov with a BugFrag to
burn and without one, which leaves it a Recov; and after BN4's DrkCanon.
Before 24 December 2026 only BN5's own DarkChips let one out, and a run
plays DrkSword, DarkThnd and DrkRecov by BN6's rule, so a DS chip won
with one of them did nothing after it."""

# (a run's first layer, MegaMan free on it; no battle but the step's)
START = 'layer --seed 15 --net-biome 0 --dev god,quiet,hp=2000'
COLONLDS, SHADOWMAN, DRKRECOV, DRKCANON = (492, 'C'), (493, 'S'), 288, 695
# (a CanladEX two panels before MegaMan, held still from the start, as far as Colonel's cut reaches: DrkCanon's power is
# the HP he has lost, none here)
FOE, HP = '205@42 mm@22', 280


def pick(hand, *cards):
    """Cards of `hand` picked in this order, then OK. The cursor opens on its first dark chip (BN6's rule, 0x0802806C)."""
    moves, at = [], hand.index('D')
    for c in map(hand.index, cards):
        moves += ['press RIGHT; wait 6'] * (c - at) + ['press LEFT; wait 6'] * (at - c) + ['press A; wait 10']
        at = c
    return [('do', '; '.join(moves)), ('expect', f'handpicks={len(cards)}'), ('do', 'press START; wait 10; press A'),
            ('until', f'hand={len(cards)}', 600)]


def used(chip, let_out):
    """The Navi's chip, next in hand, used at the foe: his hit, or none."""
    return [
        ('expect', f'nextchip={chip}'),
        ('expect', 'nextchipfrom=bn5'),
        ('expect', f'enemyhp={HP}'),
        ('repeat', 'press A; wait 30', 'hand=0'),
        *([('until', f'enemyhp<{HP}', 900)] if let_out else [('do', 'wait 600'), ('expect', f'enemyhp={HP}')]),
    ]


def gate(guards, dark=0, let_out=False, bugfrag=False, needs=('bn5',), chip=COLONLDS, hand='DDNDD'):
    """BN5's `chip` used after one of `dark` or, `dark` 0, with none used. (`hand`: the five this seed deals of a folder
    half and half, D a dark chip and N the Navi's; the BugFrag's talk before the battle deals it others)"""
    navi, code = chip
    named = {'D': f'{dark or DRKRECOV}*', 'N': f'{navi}{code}'}
    return dict(
        START=START + (' --talk bugfrag:300' if bugfrag else ''), NEEDS=needs, GUARDS=guards,
        STEPS=[
            *([('until', 'bugfrags=1', 900)] if bugfrag else [('expect', 'bugfrags=0')]),
            ('do', f'chip {navi} {code} 29; chip {dark or DRKRECOV} * 14; foes {FOE}'),
            ('until', f'drawn~{navi}{code}', 900),
            ('expect', 'drawn=' + ' '.join(named[c] for c in hand)),
            *pick(hand, *('DN' if dark else 'N')),
            ('until', 'custom>=1', 900),
            ('do', 'status paralysis 3000'),
            *([('repeat', 'press A; wait 60', 'hand=1'), ('do', 'wait 240')] if dark else []),
            *([('expect', 'bugfrags=0')] if bugfrag else []),
            *used(navi, let_out),
        ])


MANY = {
    'alone': gate("ColonlDS with no dark power before it in the battle: used up, and the foe untouched."),
    'after-bn6': gate("ColonlDS after DrkRecov's dark power, a BugFrag burnt: Colonel comes and hits.", DRKRECOV, True, bugfrag=True, hand='NDNDD'),
    'after-bn6/no-bugfrag': gate("ColonlDS after a DrkRecov that ran as its base chip for want of a BugFrag: no dark power, so nothing.", DRKRECOV),
    'after-bn4': gate("ColonlDS after BN4's DrkCanon, which burns no BugFrag: Colonel comes and hits.", DRKCANON, True, needs=('bn4', 'bn5')),
    'after-bn4/first-chip': gate("ShadowMan's first chip, which BN5 shuts while MegaMan is dark, after DrkCanon: his mood is his own still, and it hits.",
                                 DRKCANON, True, needs=('bn4', 'bn5'), chip=SHADOWMAN),
}
