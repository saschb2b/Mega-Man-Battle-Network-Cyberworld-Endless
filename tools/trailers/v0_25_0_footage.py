"""0.25.0's trailer footage, the single-game scenes: each a scripted headless run (tools/trailer.py's capture()).

Every scene here was run as capture() runs it (the whole ROM folder mounted, a fresh data folder) and its frames
looked at, 30 November 2026. A sample is every second game frame from `first`: sample = (frame - first) // 2.

    python3 -c "import sys; sys.path.insert(0,'tools'); import trailer; trailer.WORK='.build/trailer-0.25.0'
    from trailers import v0_25_0_footage as f; f.prep(trailer.WORK); trailer.capture_all(f.SCENES, False)"
"""

import os

AUTO = {'CYBERWORLD_AUTOPILOT': '1'}
WEAK = {'CYBERWORLD_AUTOPILOT': 'weak'}
WORK = '/src/.build/trailer-0.25.0'


def frames(script):
    """the frames an --input script takes (its steps are durations, held in sequence)"""
    return sum(int(step.split(':')[0]) for step in script.split(',') if step)


# a layer's arrival paged (MegaMan free at 470)
ARRIVE = '150:,' + '6:A,4:,' * 30 + '20:,'
# a battle's arrival paged for good (780) and the foes step
ARRIVED = '150:,' + '6:A,4:,' * 60 + '30:,'


def net(seed, depth, dev, biome=None, setup=None):
    b = ['--net-biome', biome] if biome is not None else []
    s = ['--setup', setup] if setup else []
    return ['--scene', 'emu', '--run-depth', str(depth), '--seed', str(seed), *b, *s, '--dev', dev]


# ---- 1. CHOOSE YOUR WAY: the ROUTE screen (docs/game/ways-on.md; tests/scenarios/layer_way.py, home_hp.py) ----

# act 2's first layer, its exit pad a fork: seed 4 with Liberation and the Glitch layer off (the Undernet's row),
# seed 7 (a dark layer's row), seed 3 with --dev glitch (the Glitch layer's)
UNDER = net(4, 4, 'quiet', setup='endless,0,0,0,0,5')
DARK = net(7, 4, 'quiet')
GLITCH = net(3, 4, 'glitch,quiet')
# MegaMan two panels off the exit pad, facing it (by exitside), a look, the walk on: the screen opens
ONTO = '0:by exitside,60:,40:AHEAD,'
PAD = ARRIVE + ONTO + '200:,6:DOWN,120:,6:UP,120:'
ROWS = ARRIVE + ONTO + '120:,' + '6:DOWN,110:,6:UP,110:,' * 3
# ... the risked row taken: the row blinks, the light runs the route, the screen parts over the warp, the layer's card
TAKE = (ARRIVE + ONTO + '170:,6:DOWN,110:,6:A,350:,' + '6:A,54:,' * 10
        + '60:DOWN+LEFT,60:DOWN+RIGHT,60:UP+RIGHT,60:UP+LEFT,40:')
# Lan's HP after act 2 (seed 3; build.py's route-home): its words paged, the pink pad walked onto
HP = ['--scene', 'home', '--run-depth', '7', '--seed', '3']
HP_PAGED = '600:,' + '6:A,94:,' * 6
HP_PAD = HP_PAGED + '0:place 92 -1 1,50:,76:UP+RIGHT,'
HOME_WAYS = HP_PAD + '200:,6:DOWN,130:,6:UP,100:,6:R,160:,6:DOWN,130:,6:L,120:'
TEASES = HP_PAD + '200:,6:DOWN,130:,6:DOWN,260:,6:UP,100:'

SCENES = {
    # name: (argv, env, script, first, last)   # as tools/trailer.py's capture() takes them
    'route-pad': (UNDER, {}, PAD, frames(ARRIVE) + 10, frames(PAD)),
    'route-rows': (DARK, {}, ROWS, frames(ARRIVE) + 10, frames(ROWS)),
    'route-home': (HP, {}, HOME_WAYS, frames(HP_PAGED) + 40, frames(HOME_WAYS)),
    'route-teases': (HP + ['--setup', 'short,0,0,0'], {}, TEASES, frames(HP_PAGED) + 10, frames(TEASES)),
    'route-missed': (HP + ['--dev', 'missed'], {}, TEASES, frames(HP_PAGED) + 10, frames(TEASES)),
    'route-take': (UNDER, {}, TAKE, frames(ARRIVE) + 10, frames(TAKE)),
    'route-take-glitch': (GLITCH, {}, TAKE, frames(ARRIVE) + 10, frames(TAKE)),
    'route-glitch-pad': (GLITCH, {}, ARRIVE + '0:by exitside,400:,40:AHEAD,200:', frames(ARRIVE) + 10, frames(ARRIVE) + 640),
}



def cmd(commands):
    """tools/play.py's commands as --input's steps (build.py's n24_script): press 6 and 6 free, mash 4 and 6 a go"""
    steps = []
    for c in commands.split(';'):
        w = c.split()
        if not w:
            continue
        if w[0] == 'press':
            steps += [f'{w[2] if len(w) > 2 else 6}:{w[1]}', '6:']
        elif w[0] == 'hold':
            steps.append(f'{w[2]}:{w[1]}')
        elif w[0] == 'wait':
            steps.append(f'{w[1]}:')
        elif w[0] == 'mash':
            steps += [f'4:{w[1]}', '6:'] * max(1, int(w[2]) // 10)
        else:
            steps.append('0:' + ' '.join(w))
    assert len(steps) <= 512, len(steps)
    return ','.join(steps)


# ---- 4. ONE FORM A RUN (docs/game/meta/forms.md; tests/scenarios/forms.py, xrom_souls.py; build.py's N241_SOUL) ----

# three Mettaur3 (120 HP; they come to MegaMan's row) to strike, MegaMan a column forward
FOE = '03@42/03@51/03@63/mm@32'
# a SOUL BN4 run (form=3) at layer 3's guardian, who pays the Soul of his kind: `by arena` and a walk in, his card and
# words paged, OK on the first Custom screen, the buster (onehit: no step turns it off again, so the Soul's foes fall to a hit each), his last word, his Guardian
# Data and its pick taken; then a folder of the Soul's chip, the foes, the chip picked, UNITE under OK, OK
def guardian(navi, form, biome=None, hit='onehit,'):
    b = ['--net-biome', biome] if biome else []
    return ['--scene', 'emu', '--seed', '3', '--run-depth', '3', *b, '--guardian', str(navi), '--dev', f'form={form},{hit}quiet,god,hp=2000']


ARENA = ('wait 150; mash A 300; wait 20; by arena; wait 10; hold AHEAD 60; wait 310; mash A 60; wait 20; hold AHEAD 80; wait 320; '
         'mash A 200; wait 300; press START; wait 10; press A; wait 260; ')
DELETED = 'mash B 200; wait 200; mash A 100; wait 300; mash A 200; wait 200; mash A 100; wait 60; '
UNITED = ('chip %s 30; wait 300; press A; wait 120; mash A 60; wait 60; foes ' + FOE + '; wait 300; press A; wait 10; press START; wait 10; '
          'press DOWN; wait 10; press A; wait 60; press START; wait 10; press A; wait 260; ')


PICK = '6:A,10:,6:RIGHT,10:,6:A,10:,6:RIGHT,10:,6:A,20:,'
SHOTS = '200:,' + '110:B,40:,6:A,70:,' * 3 + '110:B,80:'
# BN4's Souls come only from a guardian, and the switch that ends his fight at a hit (onehit) is never off again in
# that game: so prep(work) plays each guardian's run first (PREP, their last frame alone kept), copies its data folder
# (SAVED), and the Soul's scene is CONTINUE from the title on the run he paid, the foes at their own HP
PREP = {   # name: (argv, script, last frame), run in this order
    'prep-fire': (guardian(1, 3), cmd(ARENA + DELETED), frames(cmd(ARENA + DELETED))),                    # HeatMan pays FireSoul
    'prep-wind': (guardian(8, 3), cmd(ARENA + DELETED), frames(cmd(ARENA + DELETED))),                    # TenguMan WindSoul
    # (Colonel stands a row lower: a step down first)
    'prep-junk': (guardian(18, 3), cmd(ARENA + 'press DOWN; ' + DELETED), frames(cmd(ARENA + 'press DOWN; ' + DELETED))),   # Colonel JunkSoul
}
SAVED = {'form-soul4-a': 'prep-fire', 'form-soul4-b': 'prep-wind', 'form-soul4-c': 'prep-junk'}


def prep(work, keep=False):
    """PREP's runs in order, then each scene of SAVED its own copy of its run's data folder (work/saved-SCENE)"""
    import shutil
    import sys
    trailer = sys.modules.get('trailer') or __import__('trailer')
    for name, (argv, script, last) in PREP.items():
        if keep and os.path.isdir(os.path.join(work, 'data-' + name)):
            continue
        trailer.capture(name, argv, {}, script, last, last)
    for scene, name in SAVED.items():
        shutil.rmtree(os.path.join(work, 'saved-' + scene), ignore_errors=True)
        shutil.copytree(os.path.join(work, 'data-' + name), os.path.join(work, 'saved-' + scene))


# CONTINUE from the title on the run a guardian paid, its arrival paged; the Soul's chip as the whole folder, the
# foes, the chip picked (A), UNITE under OK (START, DOWN, A), OK (START, A); then charged shots and chips
def soul4(scene, chip, pages=40):
    # (the run goes on at the Guardian Data, as its checkpoint kept it: the data's boxes and its pick again, an A each)
    start = '60:,6:START,60:,6:A,400:,' + '6:A,30:,' * pages
    script = (start + f'0:chip {chip} 30,0:foes {FOE},260:,'
              + '6:A,10:,6:A,10:,6:A,20:,6:START,10:,6:DOWN,10:,6:A,60:,6:START,10:,6:A,' + SHOTS)
    return (['--scene', 'title', '--dev', 'quiet,god,hp=2000', '--data-dir', f'{WORK}/saved-{scene}'], {}, script, frames(start) + 100, frames(script))


# a Soul of BN5's united (0.24.0's soul5): held by the souls mask (bit k Team Colonel's Soul 7 + k: 1 Colonel's,
# 2 ShadowMan's, 4 NumberMan's, 8 TomahawkMan's, 0x10 KnightMan's, 0x20 ToadMan's), a folder of one chip of its kind
SOUL_SHOTS = '200:,' + '170:B,40:,6:A,70:,' * 3 + '170:B,80:'
UNITE = ARRIVED + f'0:foes {FOE},260:,' + '6:A,10:,6:A,10:,6:A,20:,6:START,10:,6:DOWN,10:,6:A,60:,6:START,10:,6:A,' + SOUL_SHOTS


def soul5(mask, chip):
    return (net(15, 2, f'quiet,god,hp=2000,form=2,souls={mask:#x},folder={chip}', '0'), {}, UNITE, 1000, frames(UNITE))


# a Cross taken (0.24.0's cross): CROSSSELECT (UP, A), OK; then charged shots and chips
CROSS = ARRIVED + f'0:foes {FOE},260:,' + '6:UP,30:,6:A,60:,' + PICK + '6:START,10:,6:A,' + SHOTS


def cross(n):
    """the setup's Cross n (1-5 Gregar's: Heat, Elec, Slash, Erase, Charge) taken on the first Custom screen"""
    return (net(1, 2, 'quiet,god', setup=f'short,0,0,0,{n}'), {}, CROSS, 1000, frames(CROSS))


# Beast Out (--dev powers; 0.24.0's): on the Custom screen five Right and Down to the star, A, START to OK, A
BEAST = ('150:,' + '6:A,4:,' * 60 + '30:,0:foes 254@52/20C@41/260@63,260:,' + '6:RIGHT,6:,' * 5
         + '6:DOWN,6:,10:,6:A,6:,90:,6:START,6:,20:,6:A,6:,240:,'
         + '60:B,6:,4:A,30:,6:UP,10:,60:B,6:,4:A,30:,6:DOWN,10:,' * 4)
# the setup over a profile with both Soul forms open (--dev folders), its cursor on Form, the new row: Right to
# SOUL BN5 and SOUL BN4, Down to the Soul brought (none won yet) and Up, Right round to CROSS and on
ROW = '150:,6:RIGHT,130:,6:RIGHT,130:,6:DOWN,80:,6:UP,50:,6:RIGHT,130:,6:RIGHT,130:'

SCENES.update({
    'setup-form': (['--scene', 'setup', '--dev', 'folders'], {}, ROW, 60, frames(ROW)),
    'form-soul4-a': soul4('form-soul4-a', '107 D'),     # FireSoul (FireHit1)
    'form-soul4-b': soul4('form-soul4-b', '4 *'),       # WindSoul (AirShot)
    'form-soul4-c': soul4('form-soul4-c', '143 *'),     # JunkSoul (RockCube)
    'form-soul5-a': soul5(0x10, 140),      # KnightSoul
    'form-soul5-b': soul5(0x02, 177),      # ShadowSoul
    'form-soul5-c': soul5(0x08, 116),      # TomahawkSoul
    'form-soul5-d': soul5(0x01, 143),      # ColonelSoul
    'form-cross': cross(3),                # SlashCross
    'form-cross-b': cross(1),              # HeatCross
    'form-cross-c': cross(5),              # ChargeCross
    'form-beast': (['--scene', 'emu', '--run-depth', '4', '--seed', '4', '--net-biome', 'x1', '--dev', 'quiet,god,powers'], {}, BEAST, 1000, frames(BEAST)),
})
# the guardian deleted, his last word, his Guardian Data: its boxes read, a box an A
_r = cmd(ARENA + 'mash B 100; wipe; mash B 100; wait 200; mash A 100; wait 300; ' + 'press A; wait 90; ' * 9 + 'wait 200')
SCENES['form-reward'] = (guardian(1, 3, hit=''), {}, _r, frames(cmd(ARENA)) - 300, frames(_r))
SCENES['form-reward-cross'] = (guardian(29, 1, 'x0', hit=''), {}, _r, frames(cmd(ARENA)) - 300, frames(_r))


# ---- 2. THE TOURNAMENT (docs/game/tournament.md; tests/scenarios/extras_tourney.py) ----

# act 3's first layer (seed 12, Sky HP), a tournament on it whatever the seed's coin (--dev tourney): BN4's BurnerMan,
# AquaMan V2, then TenguMan in the final
TOURNEY = ['--scene', 'emu', '--seed', '12', '--run-depth', '7', '--dev']
LAYER = 'wait 150; mash A 300; wait 30; '
# the ring: MegaMan two panels off the projector (the layer's third of the tournament's), a look, the walk up
RING = cmd(LAYER + 'by tourney3side; wait 240; hold AHEAD 14; wait 240')
# ... checked: his word, then BN4's bracket to study, left with A
BRACKET = cmd(LAYER + 'by tourney3side; wait 60; hold AHEAD 14; wait 40; press A; wait 110; press A; wait 420; press A; wait 200')
# the Mr.Prog: his welcome and terms a box an A, the question on No, Left to Yes, A: the run saved, BN4's screen with
# every entrant, left with A, round 1's card
def ask(boxes=5):
    return cmd(LAYER + 'by tourneyside; wait 60; hold AHEAD 14; wait 30; press A; wait 100; ' + 'press A; wait 100; ' * boxes
               + 'wait 40; press LEFT; wait 90; press A; wait 260; press A; wait 420')


ASK = ask()
GROWN = ask(6)   # (a later tournament's Mr.Prog greets the last one's champion: a box more)
# a tournament won by hand (tourneyyes: entered unasked): round 1's Custom screen left by OK, the buster, then the wipe
# step (every foe's HP 0 from there on: no step turns it off again, so rounds 2 and 3 fall as they begin); A, START
# and A in turn through round 2 to the final's card; the final's Custom screen left by OK; then its RESULT, BN4's
# screen with the champion, the Mr.Prog's words and the prize, a box an A
WON = cmd(LAYER + 'wait 370; press START; wait 10; press A; wait 300; mash B 100; wipe; wait 60; '
          + 'mash A 40; press START; wait 10; press A; wait 20; ' * 17)
CHAMPION = WON + ',' + cmd('wait 330; press START; wait 10; press A; wait 420; ' + 'press A; wait 110; ' * 12 + 'wait 120')
SCENES.update({
    'tourney-ring': (TOURNEY + ['quiet,tourney'], {}, RING, frames(cmd(LAYER)) + 10, frames(RING)),
    'tourney-bracket': (TOURNEY + ['quiet,tourney'], {}, BRACKET, frames(cmd(LAYER)) + 10, frames(BRACKET)),
    'tourney-ask': (TOURNEY + ['quiet,tourney'], {}, ASK, frames(cmd(LAYER)) + 10, frames(ASK)),
    # (round 1 fought by the autopilot at the Navi's own HP, ended by the wipe step, round 2's card and its first frames)
    'tourney-round': (TOURNEY + ['quiet,tourney,tourneyyes,god,hp=900'], AUTO, '1500:,0:wipe', 300, 2520),
    'tourney-champion': (TOURNEY + ['quiet,tourney,tourneyyes,god,hp=900'], {}, CHAMPION, frames(WON) - 100, frames(CHAMPION)),
    # a run's later tournaments (tourneyrank=N): the Red Sun, the Eagle; and the Free Tournament, whose Mr.Prog asks
    # as the others' and whose bracket then stands empty for good (MISSING)
    'tourney-grown': (TOURNEY + ['quiet,tourney,tourneyrank=2'], {}, GROWN, frames(cmd(LAYER)) + 10, frames(GROWN)),
    'tourney-grown-eagle': (TOURNEY + ['quiet,tourney,tourneyrank=1'], {}, GROWN, frames(cmd(LAYER)) + 10, frames(GROWN)),
    'tourney-grown-free': (TOURNEY + ['quiet,tourney,tourneyrank=3'], {}, GROWN, frames(cmd(LAYER)) + 10, frames(GROWN) - 300),
})

# ---- 3. SET UP YOUR RUN ----

# the setup (--dev folders: every folder and both Soul forms open), its cursor on Form: Down three times to Seed, A,
# eight digits typed (Up and Down turn one, Right moves on): 25C0FFEE; A keeps it
def _digit(n):
    return ('press UP 4; wait 5; ' * n if n <= 8 else 'press DOWN 4; wait 5; ' * (16 - n)) + 'wait 8; '


SEED = cmd('wait 90; ' + 'press DOWN; wait 30; ' * 3 + 'wait 80; press A; wait 50; '
           + 'press RIGHT 4; wait 8; '.join(_digit(int(c, 16)) for c in '25C0FFEE') + 'wait 60; press A; wait 240')
# ... Up to the Folder row, turned Left to Breaker, the shelf's last, and on round
SHELF = cmd('wait 90; press UP; wait 60; press LEFT; wait 260; press LEFT; wait 110; press RIGHT; wait 260')
# Breaker in a battle (a run's first layer; seed 2's hands): AreaGrab B picked, OK, used: the column taken; the next
# Custom screen (L at the full gauge): CrakShot A, Geddon A and Cannon A picked, OK, each used
BREAKER = cmd('wait 150; mash A 600; wait 30; foes 03@42/03@51/03@63; wait 320; press A; wait 30; press START; wait 10; press A; wait 260; '
              'press A; wait 60; hold B 40; wait 30; press UP; wait 40; hold B 40; wait 60; press DOWN; wait 40; hold B 40; wait 380; '
              'press L; wait 130; ' + 'press RIGHT; wait 12; ' * 4 + 'press A; wait 20; press LEFT; wait 12; press LEFT; wait 12; press A; wait 20; '
              'press LEFT; wait 12; press A; wait 30; press START; wait 10; press A; wait 200; press A; wait 110; press A; wait 200; press A; wait 240')
# Lan's HP after act 2 (seed 3), its words paged; the lab's Navi and the sparring HeelNavi there too (--dev lab, a
# BtlrCard with ErthDrgn on it)
ROOM = HP + ['--dev', 'lab,viruses=0x10000']
HOME = 'wait 600; mash A 600; wait 30; '
# the chip archive's Mr.Prog (tests/scenarios/home_archive.py): a Cannon B put in the folder, so Cannon A and B are
# spares; from the floor before him, his talk, his list, a chip picked, his word
ARCHIVE = cmd(HOME + 'chip 1 B 1; wait 150; place -144 84 3; wait 60; ' + 'press A; wait 100; ' * 12 + 'wait 60')
# the sparring HeelNavi (home_spar.py): his words, his screen; R through the five Battlers' series and L back; A on
# Red's first round: BN6's VIRUS LIST, Mettaur and ErthDrgn picked and placed, their round, the screen again, WON
SPAR = cmd(HOME + 'place 144 -188 7; wait 60; ' + 'press A; wait 88; ' * 3 + 'press A; wait 150; ' + 'press R; wait 80; ' * 4
           + 'press L; wait 50; ' * 4 + 'wait 40; press A; wait 380; press A; wait 50; ' + 'press DOWN 3; wait 8; ' * 13
           + 'wait 30; press A; wait 50; press A; wait 50; press A; wait 50; press UP; wait 10; press A; wait 70; press A; wait 50; '
           'press A; wait 50; wait 700')
SCENES.update({
    'setup-seed': (['--scene', 'setup', '--dev', 'folders'], {}, SEED, 60, frames(SEED)),
    'setup-breaker': (['--scene', 'setup', '--dev', 'folders'], {}, SHELF, 60, frames(SHELF)),
    'breaker-battle': (['--scene', 'emu', '--seed', '2', '--setup', 'endless,11,0,0', '--dev', 'quiet,god,folders'], {}, BREAKER, 950, frames(BREAKER)),
    'archive': (ROOM, {}, ARCHIVE, frames(cmd(HOME)) + 150, frames(ARCHIVE)),
    # (without the lab's Navi: with her in the row the dev step's place before him is hers)
    'spar': (HP + ['--dev', 'viruses=0x10000'], {}, SPAR, frames(cmd(HOME)) + 10, frames(SPAR)),
})

# ---- the recap's tiles and the narrator's backdrops ----

# Options' Game page from the title (SELECT, L), Down to the Run line, Right: Always
ALWAYS = cmd('wait 60; press SELECT; wait 40; press L; wait 60; ' + 'press DOWN; wait 30; ' * 5 + 'wait 60; press RIGHT; wait 150; press LEFT; wait 80; press RIGHT; wait 150')
# Lan's HP, its people in their row: MegaMan walks along it
ROW_WALK = cmd(HOME + 'place -100 -24 1; wait 90; hold UP+RIGHT 150; wait 120')
SCENES.update({
    'run-always': (['--scene', 'title'], {}, ALWAYS, 150, frames(ALWAYS)),
    'lanhp-row': (ROOM, {}, ROW_WALK, frames(cmd(HOME)) + 10, frames(ROW_WALK)),
    # (act 2's dark layer, seed 1's: the autopilot plays its board)
    'board-drips': (['--scene', 'emu', '--run-depth', '5', '--seed', '1', '--dev', 'dark,god,onehit'], AUTO, None, 400, 1400),
    'dive-walk': (net(5, 5, 'quiet'), WEAK, None, 460, 1300),
    'area-a': (net(4, 2, 'quiet', 'x3'), WEAK, None, 460, 1000),
    'area-b': (net(4, 2, 'quiet', 'x15'), WEAK, None, 460, 1000),
    'area-c': (net(6, 8, 'quiet', '6'), WEAK, None, 460, 1000),
    'battle-a': (net(4, 4, 'quiet,god', 'x1'), AUTO, ARRIVE + '0:foes 254@52/20C@41/260@63', 560, 1500),
    'onward': (net(4, 2, 'quiet', '2'), WEAK, None, 640, 1100),
})

# a NetBattle on one machine (docs/devtools/arena.md): BN6's Practice NetBattle between two linked cores, both players
# scripts (arenaboth: OK, then charged shots; arenabusy: the second steps and shoots), the link held back three frames
SCENES['netbattle'] = (['--scene', 'emu', '--dev', 'arena,arenaboth,arenabusy,arenadelay=3,arenahp=600,arenaseed=7'], {}, None, 900, 3000)

TRY = {}

# Marked by eye on 30 November 2026 from the sheets (.build/trailer-0.25.0/sheets/) and single frames around each
# moment: scene -> {sample: what it shows}, the samples worth starting a shot on (a shot plays 48 samples), in order.
# The cut's at(scene, mark) picks the first sample whose words start with the mark, so each starts with the words the
# cut looks for; what to steer clear of carries 'avoid', 'banner', 'black', 'white', 'dim', 'typing' or 'idle'.
_ROUTE_HP = {0: "pad ahead: Lan's HP, MegaMan walks onto the pink pad", 56: 'black (one frame)',
             57: 'screen opens (fading in to 63)'}
MARKS = {
    # ---- the ROUTE screen ----
    'route-pad': {0: 'pad ahead: MegaMan before the exit pad, Oran Area, layer 4', 41: 'black (one frame)',
                  42: 'screen opens (fading in to 48)',
                  48: "rows: Oran Area 2, Shop, heal and programs; the Undernet, No shop/heal, Tough viruses, richer data",
                  126: "read: Someone's selling chips, too!",
                  145: 'cursor on risked row: the Undernet, Tougher viruses, and richer data!',
                  208: 'cursor back on Oran Area 2'},
    'route-rows': {0: 'pad ahead: MegaMan walks to the exit pad, Aquarium HP, layer 4', 41: 'black (one frame)',
                   42: 'screen opens (fading in to 48)',
                   48: "rows: Aquarium HP 2, Shop, heal and programs; Dark layer, No shop/heal, Liberation, speed pays",
                   105: "cursor on risked row: Dark layer, Lan... It's gone dark!",
                   163: "rows again: the cursor back on Aquarium HP 2, Someone's selling programs!",
                   221: 'cursor on risked row again', 279: 'cursor up again', 337: 'cursor on risked row a third time'},
    'route-home': {0: "pad ahead: Lan's HP, MegaMan walks onto the pink pad", 41: 'black (one frame)',
                   42: 'screen opens (fading in to 48): Aquarium HP and SciLab Area, both NEW',
                   48: "rows: Aquarium HP and SciLab Area; its read cut at three lines (Friendly data... Someone's), avoid",
                   126: "signal: And a strong Navi's signal... (to 142)",
                   143: 'read: SciLab Area, Whoa... The data over there is old!',
                   211: 'cursor back on Aquarium HP',
                   264: 'go back page (R): Sky HP and End Area, +10% each, GUARDIANS +10% HP; This one leads back to Sky HP!',
                   347: 'go back: End Area, This one leads back to End Area!', 415: 'route page again (L)'},
    'route-teases': _ROUTE_HP | {
        63: "rows: Aquarium HP, SciLab Area, Sealed: Clear Secret Area; the read cut at three lines (Friendly data... Someone's)",
        141: "signal: And a strong Navi's signal...", 158: 'read: SciLab Area, Whoa... The data over there is old!',
        226: 'sealed: the cursor on the Sealed row, A dark way leads down here...',
        311: "sealed read cut: It's sealed. Clearing the Secret Area (no fourth line), avoid",
        359: 'cursor back on SciLab Area'},
    'route-missed': _ROUTE_HP | {
        63: 'rows: Aquarium HP, SciLab Area, ::??? Left in the dark', 141: "signal: And a strong Navi's signal...",
        158: 'read: SciLab Area, Whoa... The data over there is old!',
        226: 'missed row: ::??? Left in the dark, Lan... That dark spot, back there.',
        311: 'missed row: What was it hiding?', 359: 'cursor back on SciLab Area'},
    'route-take': {0: 'pad ahead: MegaMan walks to the exit pad, Oran Area', 41: 'black (one frame)',
                   42: 'screen opens (fading in to 48)', 48: 'rows: Oran Area 2 and the Undernet',
                   130: 'cursor on risked row: the Undernet, Tougher viruses, and richer data!',
                   182: 'row blinks (188 to 196), the light runs (196), the screen parts (210), the warp (217 to 226)',
                   196: 'light runs the route in the map, bottom left (to 209)',
                   210: 'screen parts over the warp (to 216), the warp beam on the pad (217)',
                   227: 'black (to 238)', 239: 'the Undernet fades in, MegaMan beams down (247 to 253)',
                   262: 'card: Act 2, Undernet, Tough viruses, richer data; Run saved (to 350)',
                   356: 'chat: MegaMan and Lan on the Undernet copy, typing to the end'},
    'route-take-glitch': {0: 'glitch pad: the exit pad flickering, Sky HP, layer 4', 41: 'black (one frame)',
                          42: 'screen opens (fading in to 48)',
                          48: 'rows: Sky HP 2 and ???, No shop/heal, It keeps changing',
                          130: "cursor on risked row: ???, W-Whoa... Lan, this one's wrong.",
                          182: 'row blinks (188 to 196), the light runs (196), the screen parts (210), the warp (217 to 226)',
                          196: 'light runs the route in the map (to 209)', 210: 'screen parts over the warp (to 216)',
                          227: 'black (to 236)', 237: "the Glitch layer fades in, MegaMan on it, Layer 5?, Run saved",
                          257: 'card: Act 2, Sky HP, It keeps changing (to 350)',
                          360: 'chat: Lan... Everything here just flickered. (typing to the end)'},
    'route-glitch-pad': {0: 'glitch pad: the exit pad flickering, its middle changing, Sky HP, layer 4',
                         84: 'torn: the pad tears into a red and green warp pad',
                         91: 'torn pad flickering red and green, MegaMan by it (to 200)',
                         203: 'MegaMan walks onto the torn pad', 211: 'black (one frame)',
                         212: 'screen opens (fading in to 218)',
                         224: 'rows: Sky HP 2 and ???, It keeps changing; the ??? flickers (??%)'},
    # ---- the tournament ----
    'tourney-ring': {0: "ring: MegaMan on the ring, BN4's hologram projector, the Mr.Prog and a Navi looking on, Sky HP",
                     116: 'ring: MegaMan walks up to the projector (to 130)',
                     132: 'hologram: MegaMan before the projector and its hologram (to the end)'},
    'tourney-bracket': {0: 'ring: MegaMan walks up to the projector (20 to 40)',
                        60: "chat: MegaMan, The tournament's entrants, Lan! (typing to 90)", 118: 'black (one frame)',
                        120: "bracket: BN4's Den Battle Tournament, its eight entrants (to 335)",
                        339: 'black (to 348)', 355: 'ring again: a warp beam onto MegaMan (360), back at the projector'},
    'tourney-ask': {0: 'ring: MegaMan walks to the Mr.Prog', 60: 'chat: WELCOME, NETBATTLER! (typing to 80)',
                    140: 'chat: THE DEN BATTLE TOURNAMENT IS...', 180: 'chat: THREE ROUNDS IN A ROW, NO PATCH-UPS!',
                    240: "chat: THE CHAMPION TAKES THE FINAL'S NAVI CHIP!", 280: "chat: ONE TRY! LOSE, AND YOU'RE OUT.",
                    345: 'question: ENTER THE TOURNAMENT? Yes / No, on No', 420: 'yes: the cursor on Yes',
                    459: 'black (one frame)', 460: 'bracket: the Den Battle Tournament, its entrants (to 590)',
                    600: 'black (to 609)', 612: 'ring: a warp beam, Run saved',
                    640: 'round 1 card: BurnerMan, The Roaring Burner', 715: 'warp, then white (725 to 764)',
                    770: 'round 1: the battle fades in'},
    'tourney-round': {0: 'dim: the projector fading in', 20: 'round 1 card: BurnerMan, The Roaring Burner (to 100)',
                      108: 'warp, then white (114 to 153)', 160: 'round 1: the Custom screen, WideSwrd (to 215)',
                      216: 'round 1: the field, BurnerMan 600; BATTLE START banner (243 to 270)',
                      275: "round 1: MegaMan's WideSwrd and Sword, BurnerMan's flame towers (to 500)",
                      540: 'round 1: the Custom screen again; BATTLE START banner (594 to 630)',
                      640: 'BurnerMan blown up (the wipe step), ENEMY DELETED (675)', 729: 'result: NO DATA',
                      798: 'black (to 814)', 822: 'bracket: MegaMan through to round 2 (834 to 846), black (850 to 858)',
                      864: 'ring: MegaMan back on the projector', 885: 'round 2 card: AquaMan V2, The Rushing Tide',
                      972: 'warp, then white (974 to 1013)',
                      1026: 'round 2: the Custom screen; AquaMan V2 shows no HP (the wipe step), avoid; BATTLE START banner (1086 on)'},
    'tourney-champion': {0: "round: the final's card, TenguMan, Lord of the Gale", 50: 'warp, then white (64 to 103)',
                         110: "round: the final's Custom screen, Sword against TenguMan (to 230)",
                         240: 'BATTLE START banner (to 270)',
                         290: 'TenguMan blown up at once (the wipe step), ENEMY DELETED (360), avoid',
                         420: 'result: NO DATA', 540: 'dim: the layer fades in',
                         560: "champion: BN4's bracket, MegaMan at its top (564 to 575), then black (580 to 588)",
                         604: 'champion: MEGAMAN WINS THE DEN BATTLE TOURNAMENT! (typing to 630), the Mr.Prog off screen',
                         690: 'prize: MegaMan got: "TenguMan *"!!', 750: 'chat: Lan, We won the whole thing, MegaMan!!',
                         830: 'chat: Champion colors, Lan! We won it all! Run saved',
                         931: 'prize: MegaMan got: "Tournament colors"!!',
                         1000: 'idle: MegaMan alone on an empty stretch of the layer to the end, avoid'},
    'tourney-grown': {0: "ring: MegaMan to the Mr.Prog, the Red Sun's projector", 63: 'chat: WELCOME, NETBATTLER!',
                      126: 'chat: THE EAGLE CHAMPION! (the last one won)',
                      168: 'red sun: THIS IS THE RED SUN TOURNAMENT! (typing to 189)',
                      231: 'chat: THREE ROUNDS IN A ROW, NO PATCH-UPS!',
                      294: 'chat: THE CHAMPION TAKES ALL THREE NAVI CHIPS!', 336: "chat: ONE TRY! LOSE, AND YOU'RE OUT.",
                      399: 'question: ENTER THE TOURNAMENT? on No', 462: 'yes: the cursor on Yes', 515: 'black (one frame)',
                      520: 'bracket: the Red Sun Tournament, its entrants (to 650)', 656: 'black (to 665)',
                      672: 'ring: a warp beam, Run saved', 700: 'round 1 card: GutsMan V2, The Pounding Fist',
                      777: 'warp, then white (781 to 820)'},
    'tourney-grown-eagle': {0: "ring: MegaMan to the Mr.Prog, the Eagle's projector", 63: 'chat: WELCOME, NETBATTLER!',
                            126: 'chat: OUR DEN CHAMPION! (the last one won)',
                            168: 'eagle: THIS IS THE EAGLE TOURNAMENT! (typing to 189)',
                            231: 'chat: THREE ROUNDS IN A ROW, NO PATCH-UPS!',
                            294: 'chat: THE CHAMPION TAKES TWO NAVI CHIPS!', 336: "chat: ONE TRY! LOSE, AND YOU'RE OUT.",
                            399: 'question: ENTER THE TOURNAMENT? on No', 462: 'yes: the cursor on Yes',
                            515: 'black (one frame)', 520: 'bracket: the Eagle Tournament, its entrants (to 650)',
                            656: 'black (to 665)', 672: 'ring: a warp beam, Run saved',
                            700: 'round 1 card: Roll, The Summoning Petal', 777: 'warp, then white (781 to 820)'},
    # (no shot here: the Free Tournament's bracket stands empty and hangs from 527, being fixed separately)
    'tourney-grown-free': {0: "ring: MegaMan to the Mr.Prog, the Free Tournament's projector", 51: 'chat box opens, empty',
                           68: 'chat: WELCOME, NETBATTLER!', 119: 'chat: THE RED SUN CHAMPION! (the last one won)',
                           170: 'free: THE FREE TOURNAMENT IS OPEN! (no shot: it hangs on an empty bracket, avoid)',
                           221: 'chat: THREE ROUNDS IN A ROW, NO PATCH-UPS!',
                           289: 'chat: THE CHAMPION TAKES ALL THREE NAVI CHIPS!', 340: "chat: ONE TRY! LOSE, AND YOU'RE OUT.",
                           391: 'question: ENTER THE TOURNAMENT? on No', 476: 'yes: the cursor on Yes',
                           515: 'black (one frame)',
                           520: 'bracket empty: the Free Tournament with no entrants, hung to the end, avoid'},
    # ---- set up your run ----
    'setup-seed': {0: 'form row: the setup, the cursor on Form, CROSS', 13: 'rows: Down past Folder, Form, Cross, Threat',
                   65: 'seed row: Random, A new net each time. A: type a seed',
                   130: 'seed digits: 00000000, Up or Down turns the digit, Left or Right moves',
                   143: 'seed digits turning: 1, 2, 25... (to 390)', 260: 'seed digits: 25C0... going on',
                   380: 'seed digits: 25C0FFEE whole',
                   403: 'seed kept: 25C0FFEE, Same seed, setup, ROMs and version: the same net. Opens nothing. No record'},
    'setup-breaker': {0: 'form row: the setup, the cursor on Form', 15: "folder row: Standard 11/11, BN6's own starting folder",
                      51: 'breaker: Takes their panels and breaks them. Little damage',
                      187: 'tide: Aqua chips: double on Fire, plain on the rest', 248: 'breaker again (to the end)'},
    'breaker-battle': {0: "battle: Breaker's first hand, three Mettaur3", 31: 'hand: AreaGrab B picked, OK',
                       124: 'field; BATTLE START banner (150 to 180)',
                       270: 'areagrab: AreaGrab falls on the fourth column (294 to 300), the column taken (318 to 330)',
                       340: 'buster shots at the Mettaur3s', 496: 'Invisibl banner, the field dims, avoid',
                       589: 'the gauge full, L or R',
                       651: 'hand: Vulcan1, CrakShot, Geddon, Cannon (L at the full gauge)',
                       744: 'hand: CrakShot A, Geddon A and Cannon A picked', 837: 'CHIP DATA TRANSMISSION',
                       868: 'field; BATTLE START banner (890 to 920)', 925: 'crakshot: a panel thrown at a Mettaur3',
                       1020: 'geddon: the field dims, every panel cracks (1060 to 1130)',
                       1140: 'cannon at a Mettaur3 on the cracked field'},
    'archive': {0: "teleport: Lan's HP's pad, then MegaMan before the archive (avoid 0 to 17)",
                18: "archive: MegaMan before the chip archive's Mr.Prog",
                54: "chat: HELLO, HELLO! I'M DR.HIKARI'S ARCHIVE (typing to 72)",
                108: "chat: A DIVE'S CHIPS VANISH WHEN IT ENDS.", 162: 'chat: THE LAB KEEPS THEIR DATA, THOUGH!',
                216: 'chat: SEND A SPARE CHIP IN EVERY CODE IT HAS!', 270: "chat: THEN IT'S ARCHIVED FOR GOOD!",
                324: 'chat: ARCHIVED: 0 KINDS!', 378: "chat: 10 MORE, AND A DIVE'S FIRST GIFT COMES FROM HERE!",
                432: 'chat: WHICH ONE?', 486: 'list: Cannon A and Cannon B, the spares',
                540: 'chat: Cannon A, RECEIVED!', 594: 'chat: Cannon: 1 OF 4 CODES! 3 TO GO!',
                660: 'archive: the talk over, Run saved'},
    'spar': {0: 'heelnavi: MegaMan beside the sparring HeelNavi', 37: 'chat: Heh heh... A BtlrCard, huh? (typing)',
             111: 'chat: I used to sell those.', 148: 'chat: Now I spar. No zenny, no...',
             185: 'virus battler: Red Battler, 3 rounds; Heh heh... Pick one! No zenny, no prizes.',
             259: 'virus battler: R through the series, Blue, Orange, Yellow, Gold (to 440)',
             480: 'virus battler: L back to Red (to 560)', 592: 'white (to 631)',
             636: 'round: the foes appear, Mettaur and Gunner; BATTLE START banner (678 to 708)',
             720: "virus list: BN6's VIRUS LIST, Mettaur", 900: 'virus list: ErthDrgn picked',
             990: "placed: ErthDrgn and Mettaur on MegaMan's side", 1073: 'question: Fight with this set? Yes / No',
             1110: 'BATTLE START banner (to 1150)', 1180: "round: ErthDrgn's fire on Mettaur and Gunner",
             1250: 'round: the foes blown up, YOU WIN! (1295)', 1342: 'black (to 1352)',
             1360: "chat: Heh! Not bad, kid! Round 2's up next. (the screen, WON)"},
    # ---- one form a run ----
    'setup-form': {0: 'form row: CROSS, Crosses and BeastOut. Guardians give Crosses',
                   45: "soul bn5: BN5's Souls and folder. Guardians give Souls",
                   113: "soul bn4: BN4's Souls and folder. Guardians give Souls",
                   181: 'soul row: Down, Soul None, Win a Soul to start with it', 224: 'form row again: SOUL BN4',
                   252: 'cross: Right round to CROSS', 320: 'soul bn5 again'},
    'form-cross': {0: 'custom screen: Cannon, Recov10, WideSwrd; CROSSSELECT', 32: 'cross select: SlashCross',
                   60: 'hand: Cannon, Recov10, WideSwrd picked (to 125)', 128: 'field, then dim (150 to 170)',
                   170: 'flash: the dark, MegaMan turns into SlashCross (176 to 210)',
                   215: 'united: MegaMan in SlashCross; BATTLE START banner (224 to 250)',
                   256: 'cannon at a Mettaur3', 288: "slash: SlashCross's sword, a Mettaur3 hit (120 to 79)",
                   384: 'recov10, then WideSwrd (400)',
                   416: "charged shot: SlashCross's dash slash, MegaMan flickers off his panels (426 to 456)",
                   496: 'charged shot: the pink charge, the slash across (512)', 592: 'charged shot again (592 to 616)'},
    'form-cross-b': {0: 'custom screen: Cannon, Recov10, WideSwrd; CROSSSELECT', 32: 'cross select: HeatCross',
                     60: 'hand: Cannon, Recov10, WideSwrd picked (to 125)', 128: 'field, then dim (150 to 170)',
                     170: 'flash: the dark, MegaMan turns into HeatCross (176 to 210)',
                     215: 'united: MegaMan in HeatCross; BATTLE START banner (224 to 250)',
                     256: 'cannon at a Mettaur3 (120 to 78)',
                     384: "charged shot: the pink charge, HeatCross's flame down the row (400), Mettaur3s to 86 and 50",
                     512: 'charged shot again: flames over two Mettaur3s (to 50)'},
    'form-cross-c': {0: 'custom screen: Cannon, Recov10, WideSwrd; CROSSSELECT', 32: 'cross select: ChargeCross',
                     60: 'hand: Cannon, Recov10, WideSwrd picked (to 125)', 128: 'field, then dim (150 to 170)',
                     170: 'flash: the dark, MegaMan turns into ChargeCross (176 to 210)',
                     215: 'united: MegaMan in ChargeCross; BATTLE START banner (224 to 250)',
                     256: 'cannon at a Mettaur3 (120 to 79)', 384: 'charged shot: a Mettaur3 hit (79 to 29)',
                     510: 'charged shot: a Mettaur3 blown up (528)'},
    'form-beast': {0: 'custom screen: Cannon, MiniBomb', 51: 'beast out marked on the Custom screen',
                   119: 'CHIP DATA TRANSMISSION', 136: 'field, then dim', 170: 'flash: the dark, MegaMan alone',
                   187: 'flash: the purple flare', 204: 'flash: the beast in white',
                   221: 'united: MegaMan Beast Out, the field fades in', 238: 'BATTLE START banner (to 260)',
                   272: 'beast: his shots, the foes\' fire towers (Draggin, Powie, Marina)', 400: 'beast: hits, the gauge full',
                   520: 'beast: the fight goes on'},
    'form-reward': {0: "custom screen: CrakShot, HeatMan's arena (HeatMan 700)",
                    27: 'field; BATTLE START banner (54 to 80)', 81: 'the fight: HeatMan barely touched (698)',
                    216: 'HeatMan blown up (the wipe step, 243), ENEMY DELETED (270)', 324: 'result: 300 z (351 to 405)',
                    409: 'black (to 427)', 432: "the arena: HeatMan's last word, Ngh... My fire... went out...",
                    567: 'the Guardian Data, Run saved (594)',
                    654: "chat: Whoa... HeatMan's data is changing! It's taking a Soul's shape (typing)",
                    755: 'reward: MegaMan got: FireSoul!!',
                    806: "chat: It's with us every battle now, Lan; Pick a Fire chip last, like BlkBomb; Then UNITE! Once a battle.",
                    959: 'reward: MegaMan got: "HeatMan *"!!'},
    'form-reward-cross': {0: "custom screen: CrakShot, ToadMan's arena (ToadMan 600)",
                          27: 'field; BATTLE START banner (54 to 80)', 81: 'the fight: ToadMan, his notes',
                          216: 'ToadMan blown up (the wipe step), ENEMY DELETED (270)', 324: 'result: 300 z',
                          409: 'black (to 426)', 432: 'the arena: ToadMan, The concert... is over... ribbit...',
                          567: 'the Guardian Data, Run saved',
                          654: "chat: Lan... There's a Soul in his data. Whoa... ToadMan's data is changing! (typing)",
                          755: "chat: It's taking a Cross's shape!",
                          806: 'reward: MegaMan got: "SpoutCross" and "ToadMan T"!! (typing to 848)',
                          857: "chat: Program data! Let's install one!",
                          910: 'program data: Charge+1, SoulT+1, SlipRunr, BugFrags (to 954)',
                          960: 'reward: MegaMan got: "Charge+1"!!'},
    # ---- the recap's tiles and the narrator's backdrops ----
    'run-always': {0: "options: Game page, the cursor on Controls", 38: 'run row: Hold B, B held runs on the field, as in BN6',
                   152: 'always: Run set to Always, MegaMan and Lan run on the field, B held walks',
                   233: 'hold b again', 279: 'always again (to the end)'},
    'lanhp-row': {0: "row: Lan's HP's people in their row, MegaMan at its start (still to 40)",
                  44: 'row walk: MegaMan walks along it (to 110)',
                  112: "row end: MegaMan stands by the archive's Mr.Prog (to the end)"},
    'board-drips': {0: 'phase 01 banner', 12: "board: MegaMan walks the dark layer's board, BN5's drips hanging under it",
                    96: 'board: a BonusPanel ahead', 120: 'chat: A BonusPanel! (typing)', 160: 'white flashes (162 to 181)',
                    200: 'Major Hit! banner (to 260)', 270: 'chat: That hits the nearest enemy hard!',
                    288: "the hit: the camera on a dark foe's panels (to 330)", 336: 'board: walking on',
                    410: 'chat box, empty (420 to 440); white flashes (458 to 477)'},
    'dive-walk': {0: 'walk: Oran Area, layer 5, MegaMan sets off past a Navi and Mystery Data',
                  100: 'walk: past a pink Navi', 160: 'walk: along the edge over the void',
                  260: 'walk: green circuit floors'},
    'area-a': {0: 'walk: purple floors and pink drips, layer 2', 48: 'walk: over the patterned floors',
               144: 'walk: along a narrow way (to the end)'},
    'area-b': {0: 'walk: green rails over the blue, layer 2', 96: 'walk: purple flames by the way',
               192: 'walk: to the warp pad', 234: 'warp beam, then black (245 to 258)'},
    'area-c': {0: 'walk: pink floors, layer 8', 96: 'walk: a pink Navi by the way', 156: 'walk: a fire by the way'},
    'battle-a': {0: 'white (0 to 1), the viruses appear (pixelated to 55)', 66: 'custom screen: AirShot, Cannon',
                 110: 'field; BATTLE START banner (132 to 160)',
                 165: 'the fight: buster, Cannon (176), the foes\' fire towers (220 to 330)', 341: 'a hit, smoke',
                 429: 'custom screen: Sword'},
    'onward': {0: 'walk: layer 2, a pink Navi, to the warp pad', 90: 'on the pad, the warp beam (100)',
               110: 'black (111 to 122)', 125: 'layer 3 fades in, Run saved', 140: 'walk on from the arrival pad'},
    'netbattle': {0: 'TURN 1 START banner, avoid', 26: 'netbattle: both MegaMen shoot and step (to the end)',
                  884: 'netbattle: a charged shot lands, the white flash (93 to 85)', 1014: 'netbattle: HP falling (69)'},
}
_SOUL5 = {'form-soul5-a': ('JustcOne', 'KnightMan', 'KnightSoul'), 'form-soul5-b': ('Invisibl', 'ShadowMan', 'ShadowSoul'),
          'form-soul5-c': ('Boomer', 'TomahawkMan', 'TomahawkSoul'), 'form-soul5-d': ('RockCube', 'Colonel', 'ColonelSoul')}
for _scene, (_chip, _navi, _soul) in _SOUL5.items():
    MARKS[_scene] = {0: f"custom screen: {_chip}, the folder's; picked (38)", 57: 'CHIP DATA TRANSMISSION',
                     76: 'unite: UNITE under OK (76 to 110)', 114: 'field',
                     150: f'flash: the dark, {_navi} over MegaMan (152 to 175)', 190: f'united: MegaMan in {_soul}',
                     209: 'BATTLE START banner (209 to 245)',
                     247: 'the fight: swings at three Mettaur3, one hit (120 to 119)',
                     550: 'Invisibl banner, the field dims, MegaMan hidden to about 715, avoid',
                     716: 'charged shot: the pink charge, the swing (724 to 740), no hit'}
_SOUL4 = {'form-soul4-a': ('FireHit1 D', 'FireSoul'), 'form-soul4-b': ('AirShot', 'WindSoul'),
          'form-soul4-c': ('RockCube', 'JunkSoul')}
for _scene, (_chip, _soul) in _SOUL4.items():
    MARKS[_scene] = {0: 'continue: the field fades in, the foes appear (to 60)',
                     68: f"custom screen: {_chip}, the folder's; picked (102)", 119: 'unite: UNITE under OK (119 to 165)',
                     170: 'field, then dim (187 to 210)',
                     210: "flash: the dark, the Soul's Navi by MegaMan, a sweep of light (to 242)",
                     244: f'united: MegaMan in {_soul}', 264: 'BATTLE START banner (268 to 292)'}
MARKS['form-soul4-a'].update({296: 'the field turns to grass at once (296)',
                              330: 'charged shot: a flame down the row, a Mettaur3 120 to 20 (340)',
                              425: 'charged shot again: the pink charge, the flame (442), 70',
                              544: 'Invisibl banner, the field dims, avoid'})
MARKS['form-soul4-b'].update({306: 'the fight: gusts, a hit (120 to 115, 340)',
                              425: 'charged shot: the pink charge, the wind (442 to 476), a Mettaur3 to 70',
                              561: 'the fight goes on'})
MARKS['form-soul4-c'].update({306: 'the fight: sparks over the Mettaur3s, no hit',
                              425: 'charged shot: the pink charge, no hit', 459: 'Poltrgst 150, the field dims, avoid',
                              578: 'Poltrgst again, dim, avoid'})

BN6_ONLY = ()
