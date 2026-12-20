"""MegaMan's forms (issue #774; docs/game/meta/forms.md): a run of each form
pays a guardian of another game in its own form. CROSS: BN5's ToadMan
gives SpoutCross by his kind, Aqua, never his Soul. SOUL BN5: BN6's
HeatMan gives NapalmSoul by his kind, Fire, now that it stands. SOUL BN4:
HeatMan gives BN4's one moved Soul, ThunSoul, the one the run lacks: the powers line before his data and
after it is taken, and his program draft with BN5's SoulT+1 in a Soul form
and without it in CROSS; CROSS's and the Soul forms' power then taken in
the next battle, after a quit and CONTINUE."""

# The reward checks need the autopilot to survive ToadMan's opening attack.
# Keep both Cross courses on the same seed and let the fight play out.
BASE = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --dev onehit,quiet,'
TOAD = BASE + 'hp=1000,'


# (BN5's SoulT+1, BN6's program 48: in a guardian's program draft only
# where the run's form holds Souls, and leading it where he gives one the
# run lacks; never in CROSS, where it would do nothing (docs/game/navicust.md,
# 11, No dead option))
SOULT = 'program:48'


def course(form, power, soult=None):
    """`soult`: SoulT+1 among his draft's offers (True), not (False), unread (None)"""
    draft = [] if soult is None else [('until', 'pick=draft', 2000), ('expect', f'offers{"~" if soult else "!~"}{SOULT}')]
    return [
        ('expect', f'runform={form}'),
        ('expect', 'powers=none'),
        ('until', 'battle=guardian', 4200),
        ('until', 'data=fresh|data=waiting', 4600),
        ('expect', f'powers={power}'),
        *draft,
        ('until', 'data=taken', 2000),
        ('expect', f'powers={power}'),
    ]


# (his power in the next battle: the game quit once his data is taken, a
# quit that keeps the run as it stands, then CONTINUEd without the
# autopilot, which takes neither a Cross nor UNITE, and a battle begun)
ARRIVE = [
    ('restart', '--scene title --dev onehit,quiet,god'),
    ('repeat', 'press START; wait 40', 'title=menu'),
    ('expect', 'cursor=continue'),
    ('repeat', 'press A; wait 40', 'scene=emu'),
    ('until', 'screen=map', 1200),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('do', 'foes 01@52'),
    ('until', 'phase=custom', 1200),
    ('do', 'wait 60'),
    ('expect', 'form=none'),
]
FIGHT = [
    ('repeat', 'press START; wait 10; press A; wait 60', 'phase=fight'),
    ('repeat', 'wait 10', 'custom>0', 60),
]
CROSS_USED = [*ARRIVE, ('do', 'press UP; wait 30; press A; wait 60'), *FIGHT, ('expect', 'form=SpoutCross')]


def unite(soul, chip, turns):
    """A battle's first Custom screen (xrom_souls.py's): a chip of the Soul's
    kind picked, UNITE lit and taken, OK, MegaMan united for `turns`"""
    return [
        ('until', f'drawn~{chip}', 900),
        ('repeat', 'press A; wait 10', 'handpicks=1'),
        ('expect', 'unite=lit'),
        ('expect', f'unitesoul={soul}'),
        ('do', 'press START; wait 10; press DOWN; wait 10; press A'),
        ('until', 'unite=chosen', 600),
        ('do', 'press START; wait 10; press A'),
        ('until', f'united={soul}', 900),
        ('expect', f'unitedturns={turns}'),
    ]


# (NapalmSoul, BN5's 4, by a Fire chip of BN6's, 107 (FireHit1: tests/xdiff/soul_napalm.json's): BN6's guardian 1, HeatMan,
# pays the Soul of his kind, Fire, where one stands (src/director/forms.c, forms_pay_how's PAY_KIND))
SOUL_USED = [*ARRIVE[:6], ('do', 'chip 107 D 30; foes 205@52'), *unite(4, 107, 3)]
# (ThunSoul, BN6's Soul 13 (BN4's 6), handed to UNITE with BN4's bits (soulunite_bn4_bits), by BN6's chip 30, Elec:
# tests/xdiff/soul_thun.json's)
SOUL4_USED = [*ARRIVE[:6], ('do', 'chip 30 B 30; foes 205@52'), *unite(13, 30, 3)]

MANY = {
    # (no form asked: a new run is CROSS since the forms came out from behind their flag, and ToadMan pays SpoutCross,
    # where the mix, every run's until then, paid ToadSoul)
    'new-run-cross': dict(START=TOAD.rstrip(',') + ' --guardian 29', NEEDS=('bn5',), STEPS=course('CROSS', 'SpoutCross')),
    'cross-bn5-guardian': dict(START=TOAD + 'form=1 --guardian 29', NEEDS=('bn5',), STEPS=course('CROSS', 'SpoutCross', soult=False) + CROSS_USED),
    'soul-bn5-bn6-guardian': dict(START=BASE + 'form=2 --guardian 1', NEEDS=('bn5',), STEPS=course('SOUL BN5', 'NapalmSoul', soult=True) + SOUL_USED),
    # (SoulT+1 in a Soul form: the BeastOut helper's turn more, four a unison, where CROSS takes BeastOut)
    'soul-bn5-helper-turn': dict(START='layer --seed 15 --net-biome 0 --setup short,0,0,16,0 --dev god,quiet,hp=2000,form=2,souls=0x20,folder=181',
                                 NEEDS=('bn5',), STEPS=[('expect', 'runform=SOUL BN5'), ('expect', 'runsoulturn=1'),
                                                        ('do', 'foes 205@52'), *unite(12, 181, 4)]),
    # (BN4's Souls unite in the Souls' engine BN5's ROM builds: both ROMs. ElecMan pays ThunSoul by his kind, Elec
    # (src/director/forms.c forms_pay_how); HeatMan's Fire Soul is not moved, so he paid a seeded one of those that are, which
    # turned from ThunSoul to AquaSoul as AquaSoul was moved)
    'soul-bn4-bn6-guardian': dict(START=BASE + 'form=3 --guardian 2', NEEDS=('bn5', 'bn4'), STEPS=course('SOUL BN4', 'ThunSoul', soult=True) + SOUL4_USED),
}
