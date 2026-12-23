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


# (his power in the next battle: the game quit once his data is taken and
# his words are paged, where a quit keeps the run as it stands, then CONTINUEd without the
# autopilot, which takes neither a Cross nor UNITE, and a battle begun)
ARRIVE = [
    ('until', 'quit=here', 1200),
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
SOUL_USED = [*ARRIVE[:7], ('do', 'chip 107 D 30; foes 205@52'), *unite(4, 107, 3)]
# (ThunSoul, BN6's Soul 13 (BN4's 6), handed to UNITE with BN4's bits (soulunite_bn4_bits), by BN6's chip 30, Elec:
# tests/xdiff/soul_thun.json's)
SOUL4_USED = [*ARRIVE[:7], ('do', 'chip 30 B 30; foes 205@52'), *unite(13, 30, 3)]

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

# These starts are never guardian drops. Select through the real setup so
# the rivalry, Library, saved slot and battle masks must all agree.
# (storytold=2: the opening seen before, base_camp.py's)
DS_SETUP = '--scene setup --seed 15 --net-biome 0 --dev folders,quiet,god,hp=2000,storytold=2'


def power_row(form):
    return [('repeat', 'press DOWN; wait 6', 'row=form', 8),
            ('repeat', 'press RIGHT; wait 6', f'form={form}', 4),
            ('do', 'press DOWN; wait 6'), ('expect', 'row=cross')]


DS_ROW = power_row('SOUL BN5')
RIGHT = ('do', 'press RIGHT; wait 6')
MANY['ds-locked'] = dict(
    START=DS_SETUP + ',library=2,bass=1 --marks 100', NEEDS=('bn5',),
    GUARDS='One win over Bass, the Nest mark and only Django and DjangoDS in the Library leave all three DS starts shut.',
    STEPS=[*DS_ROW, RIGHT, ('expect', 'startsoul=none')])
MANY['ds-bass-rematch'] = dict(
    START=DS_SETUP + ',bass=2', NEEDS=('bn5',),
    STEPS=[*DS_ROW, RIGHT, ('expect', 'startsoul=BassCross Gold'), RIGHT, ('expect', 'startsoul=BassCross Silver'),
           RIGHT, ('expect', 'startsoul=none')])
MANY['ds-django-library'] = dict(
    START=DS_SETUP + ',library=1', NEEDS=('bn5',),
    STEPS=[*DS_ROW, RIGHT, ('expect', 'startsoul=SolCross'), RIGHT, ('expect', 'startsoul=none')])


def ds_start(name, form='SOUL BN5', extra=()):
    return [*power_row(form), ('repeat', 'press RIGHT; wait 6', f'startsoul={name}', 3), *extra,
            ('repeat', 'press START; wait 60', 'scene=emu'), ('until', 'where=town', 900),
            ('repeat', 'mash A 60', 'held=none', 30), ('do', 'place -40 -8 7; wait 10; press R; wait 40'),
            ('until', "place=Lan's HP", 900), ('repeat', 'mash A 60', 'held=none', 20),
            ('do', 'place 267 0 1; wait 10; hold UP+RIGHT 25'), ('until', 'where=layer', 900),
            ('until', 'chat=open', 900), ('repeat', 'mash A 60', 'held=none', 30),
            ('expect', f'runform={form}'), ('expect', f'powers={name}'), ('expect', 'claims=0')]


for key, name, soul, chip, code, damage in (
    ('gold', 'BassCross Gold', 29, 1, 'A', 15),
    ('silver', 'BassCross Silver', 30, 1, 'A', 30),
    ('sol', 'SolCross', 31, 15, 'C', 120),
    ('gundels2', 'SolCross', 31, 16, 'B', 120),
    ('gundels3', 'SolCross', 31, 17, 'N', 120),
    ('django', 'SolCross', 31, 524, 'D', 120),
    ('djangosp', 'SolCross', 31, 525, 'D', 120),
    ('djangods', 'SolCross', 31, 526, 'D', 120),
    ('gundelex', 'SolCross', 31, 942, 'G', 120),
):
    MANY['ds-' + key] = dict(
        START=DS_SETUP + ',library=1,bass=2', NEEDS=('bn5',),
        STEPS=[*ds_start(name), ('do', f'chip {chip} {code} 30; foes 205@42'), *unite(soul, chip, 3),
               ('expect', f'soulsused={1 << soul:x}'), ('until', 'custom>=10', 900), ('expect', 'hand=0'),
               ('do', 'status paralysis 600'), ('do', 'hold B 160; wait 100'), ('expect', f'enemyhp={280 - damage}')])

# One Power slot across all forms. A switch of mode keeps the DS choice.
MANY['ds-all-forms'] = dict(
    START=DS_SETUP + ',bass=2,library=1', NEEDS=('bn5', 'bn4'),
    STEPS=[*power_row('CROSS'), RIGHT, ('expect', 'startsoul=BassCross Gold'),
           ('do', 'press UP; wait 6'), RIGHT, ('expect', 'form=SOUL BN5'), ('expect', 'startsoul=BassCross Gold'),
           RIGHT, ('expect', 'form=SOUL BN4'), ('expect', 'startsoul=BassCross Gold'),
           ('do', 'press DOWN; wait 6'), RIGHT, ('expect', 'startsoul=BassCross Silver'), RIGHT,
           ('expect', 'startsoul=SolCross'), ('do', 'press UP; wait 6'), RIGHT, ('expect', 'form=CROSS'),
           ('expect', 'startsoul=SolCross'), ('expect', 'startcross=none')])
MANY['ds-in-cross'] = dict(
    START=DS_SETUP.replace('folders,', '') + ',bass=2', NEEDS=('bn5', 'bn4'),
    STEPS=[*ds_start('BassCross Gold', 'CROSS'), ('expect', 'startcross=none'),
           ('do', 'chip 1 A 30; foes 205@42'), *unite(29, 1, 3)])
MANY['ds-in-bn4'] = dict(
    START=DS_SETUP + ',library=1', NEEDS=('bn5', 'bn4'),
    STEPS=[*ds_start('SolCross', 'SOUL BN4'), ('do', 'chip 524 D 30; foes 205@42'), *unite(31, 524, 3)])
MANY['ds-beast'] = dict(
    START=DS_SETUP + ',bass=2 --marks 100', NEEDS=('bn5', 'bn4'),
    STEPS=[*ds_start('BassCross Silver', 'CROSS', [('do', 'press R; wait 10; press UP; wait 8; press A; wait 8'),
                                                  ('expect', 'helpers=16')]),
           ('do', 'chip 1 A 30; foes 205@42'), ('until', 'drawn~1A', 900), ('expect', 'unite=none'), *unite(30, 1, 3)])
MANY['ds-one-slot'] = dict(
    START=BASE + 'hp=1000,god --guardian 1', NEEDS=('bn5', 'bn4'),
    STEPS=[('until', 'guardian~done', 12000), ('restart', DS_SETUP + ',bass=2'), *power_row('CROSS'),
           RIGHT, ('expect', 'startcross=HeatCross'), RIGHT, ('expect', 'startsoul=BassCross Gold'),
           ('expect', 'startcross=none'), ('do', 'press LEFT; wait 6'), ('expect', 'startcross=HeatCross'),
           ('expect', 'startsoul=none')])

# A checkpoint holds the same Cross even though neither guardian mask
# contains it. Its used bit survives the three screens until battle end.
MANY['ds-continue'] = dict(
    START=DS_SETUP + ',bass=2', NEEDS=('bn5', 'bn4'),
    STEPS=[*ds_start('BassCross Gold'), *ARRIVE[:7], ('expect', 'powers=BassCross Gold'),
           ('expect', 'soulsbn5=1000 1000'), ('do', 'chip 1 A 30; foes 205@42'), *unite(29, 1, 3)])
for left in (2, 1, 0):
    MANY['ds-continue']['STEPS'] += [
        ('until', 'custom>=100', 1500), ('do', 'press L'), ('until', 'drawn~1A', 600),
        ('expect', f'unitedturns={left}'), ('do', 'press START; wait 10; press A'), ('until', 'unite=none', 600)]
MANY['ds-continue']['STEPS'] += [
    ('until', 'united=0', 600), ('until', 'custom>=100', 1500), ('do', 'press L'), ('until', 'drawn~1A', 600),
    ('repeat', 'press A; wait 10', 'handpicks=1'), ('expect', 'unite=grey')]

for key, name, chip, code in (
    ('element', 'BassCross Gold', 107, 'D'),
    ('support', 'BassCross Silver', 154, 'A'),
    ('cannon', 'SolCross', 1, 'A'),
):
    MANY['ds-reject-' + key] = dict(
        START=DS_SETUP + ',library=1,bass=2', NEEDS=('bn5',),
        STEPS=[*ds_start(name), ('do', f'chip {chip} {code} 30; foes 205@42'), ('until', f'drawn~{chip}{code}', 900),
               ('repeat', 'press A; wait 10', 'handpicks=1'), ('expect', 'unite=grey'), ('expect', 'unitesoul=0')])

# Earn S from the copy at the end of a Short run. Play both Bass fights
# on the same profile, without a Cybeast win or the Nest mark.
SECRET = 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 8 --dev side=2,quiet,onehit,god,hp=1000'
COPY = SECRET.replace('--run-depth 8', '--setup short --run-depth 9')
BASS_MEET = [('until', 'card=grand', 12000), ('expect', 'cardsays~Bass')]
BASS_WIN = [('until', 'battle=guardian', 3000), ('repeat', 'wait 4', 'guardian~beaten', 3750), ('repeat', 'wait 4', 'staging=logout', 300)]
BASS_CALL = [('until', 'data=taken', 3000), ('until', 'guardian~done', 600),
             ('until', 'talk=director', 600), ('until', 'talk=none', 1200)]
MANY['ds-bass-story'] = dict(
    START=COPY, NEEDS=('bn5',),
    STEPS=[('until', 'guardian~ProtoMan', 1200), ('until', 'guardian~done', 15000),
           ('until', 'talk=director', 600), ('until', 'talk=none', 1200), ('until', 'title=summary', 24000),
           ('repeat', 'press A; wait 30', 'page=records', 6), ('repeat', 'press A; wait 30', 'title=start', 6),
           ('expect', 'marks=088'),
           ('restart', SECRET), *BASS_MEET, ('expect', 'version=0'), ('expect', 'bassfield=full'),
           *BASS_WIN[:2], ('repeat', 'wait 1', 'bassvoice=stone', 900), *BASS_WIN[2:], ('expect', 'bassvoice=none'), *BASS_CALL,
           ('expect', 'bassmusic=9'),
           ('restart', DS_SETUP), *DS_ROW, RIGHT, ('expect', 'startsoul=none'),
           ('restart', 'CYBERWORLD_BASS_LITE=1 ' + SECRET),
           ('until', 'basscall=1', 12000), ('expect', 'held=none'), ('expect', 'bassmusic=9'), ('expect', 'bassfield=lite'),
           ('until', 'basscall=2', 8000), ('expect', 'held=none'), ('expect', 'chat=closed'),
           *BASS_MEET, ('expect', 'version=3'), ('expect', 'cardsays~The voice at the gate'), ('expect', 'basscall=0'),
           ('repeat', 'wait 1', 'bassvoice=stone', 900), ('repeat', 'wait 1', 'bassvoice=none', 600),
           *BASS_WIN, ('do', 'wait 80'), ('expect', 'staging=logout'), ('expect', 'camera=arena'), *BASS_CALL,
           ('restart', DS_SETUP), *DS_ROW,
           RIGHT, ('expect', 'startsoul=BassCross Gold'), RIGHT, ('expect', 'startsoul=BassCross Silver')])

# Returning is optional. The ring closes on a win with either colour,
# including a first BX meeting or a player returning after further wins.
for colour, record, version in (('Gold', 'bass=2,beast=1', 1), ('Silver', 'bass=4', 3)):
    start = DS_SETUP.replace(' --net-biome 0', '') + f',side=2,onehit,{record} --marks 08'
    bring = [*ds_start('BassCross ' + colour, 'CROSS'), ('do', 'guardian; wait 1'), ('until', 'guardian~Bass', 900),
             ('expect', f'version={version}'), ('repeat', 'mash A 60; wait 30', 'held=none', 30)]
    MANY['ds-promise-' + colour.lower()] = dict(
        START=start, NEEDS=('bn5',),
        STEPS=[*bring, ('expect', 'bassring=promise'),
               ('restart', 'CYBERWORLD_AUTOPILOT=1 --scene title --dev onehit,quiet,god'), *ARRIVE[2:6],
               *BASS_MEET, ('expect', 'cardsays~A promise kept'), *BASS_WIN, *BASS_CALL, ('expect', 'bassring=whole'),
               ('restart', SECRET), *BASS_MEET, ('expect', 'bassring=whole')])
