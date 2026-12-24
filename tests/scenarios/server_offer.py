"""The three chips a won Server offers (docs/game/progression/chip-worth.md):
one that attacks, one that helps and one of either kind, each there for
what it is worth and not for its power, with a NaviCust program beside
them. By power alone two Servers in three offered three chips that hit."""

import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from programs_found import HOLDS, TAKEN, beaten  # noqa: E402


def server(seed, depth, *then):
    return dict(beaten(*then), START=f'CYBERWORLD_STATE_POS=1 --scene emu --seed {seed} --run-depth {depth} --dev quiet,god,onehit')


KINDS = [('expect', 'offerkinds=attacks helps attacks program|offerkinds=attacks helps helps program')]
MANY = {
    # HiBoomer, EnergBom and BlastMnEX by their power; the one that helps can be taken like any
    'first-act': server(3, 3, *KINDS, ('do', 'press DOWN; wait 10'), ('expect', 'pickat=2/4'), ('expect', 'pickof=chip'),
                        *TAKEN, ('moved', 'chips', 1), ('same', 'programs')),
    # ElecDrgn, Thunder and SloGauge, which does nothing to a virus
    'fourth-act': server(10, 12, *KINDS, ('expect', 'offers!~chip:172'), ('same', HOLDS)),
}
