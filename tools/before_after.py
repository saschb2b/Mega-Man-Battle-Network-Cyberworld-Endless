#!/usr/bin/env python3
"""before_after.py OLD [--new LABEL] [NAMES]: the net as release OLD drew it and
as this build does, side by side, for a release's notes (docs/releases/).

OLD's host binary is built once in a worktree of its tag (.build/before/OLD,
build.py host there); each scene below runs headless with it and with this
build's (build/host/cyberworld, build it first), on BN6's ROM alone (BN5's
beside it for a scene named for BN5), and docs/screenshots/compare-NAME.png
gets both frames at 2x, OLD's on the left, each under its version. A layer
seed makes the same layout in both where the generator kept its layouts, and
the autopilot walks it frame for frame alike, so a pair shows one spot drawn
twice.

  python3 tools/before_after.py v0.5.3 --new 0.6.0
  python3 tools/before_after.py v0.5.3 --new 0.6.0 sky nest

OLD may be any commit, and NEW too (--new-ref): a pair then isolates one
change on a layer both draw alike (a change of LAYER_MAKE between them
moves the layouts). --pick SHA applies a commit to each older tree before
it is built, as 4882961's dev steps in --input that a scene's "0:place"
needs; --pick SHA:PATH,PATH that commit's change to those files alone (a
fix's dev switch without the fix).

  python3 tools/before_after.py 1a0f974 --old-label before --new 0.8.0 --pick 4882961 way

A PLAYS entry is a course of tools/scenarios.py's steps instead (its
START and STEPS, tools/play.py's commands and the state's untils), played
by each build on BN6's ROM and the ROMs it NEEDS, the frame it ends on the
picture: a moment a scenario reaches that shot's --input does not.

--clips films WALKS instead: the same walk in both builds, side by side and
moving, into docs/clips/NAME.webm, .mp4, .png and .gif.

  python3 tools/before_after.py v0.21.0 --new 0.21.1 --clips compare-bn4-park
  python3 tools/before_after.py v0.21.1 --new 0.21.2 --clips compare-bn5-aquandl
"""
import argparse
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT)
import build  # noqa: E402

WEAK = {'CYBERWORLD_AUTOPILOT': 'weak'}
WALK = ['--scene', 'emu', '--run-depth', '1', '--dev', 'quiet']
# (an act's first layer: its card and MegaMan's words paged, then the map held from frame 730)
MAP_HELD = '250:' + ',6:A,24:' * 14 + ',60:,40:SELECT'
# (an act's middle layer: Chaud's call paged too, the map held from frame 820)
MAP_CALLED = '250:' + ',6:A,24:' * 17 + ',60:,40:SELECT'
SEASIDE_4 = ['--scene', 'emu', '--run-depth', '4', '--net-biome', '1', '--seed', '2']
# (a layer's arrival words paged, MegaMan still where he arrived by frame 530)
ARRIVED = '150:,' + '4:A,6:,' * 30 + '80:'
# name, game options, environment, frame (options and frame: or OLD's and NEW's, where they differ)
SCENES = [
    # (BlastMan's arena in the Robot Control Comp, as the autopilot walks in)
    ('robot-arena', build.RUN_7, WEAK, 1300),
    # (Mr. Weather Comp's arena ahead of a walkway, the same guardian)
    ('weather-arena', ['--scene', 'emu', '--run-depth', '3', '--seed', '7', '--net-biome', '14', '--guardian', '12'], WEAK, 900),
    # (JudgeMan's arena on an Undernet layer)
    ('undernet-arena', ['--scene', 'emu', '--run-depth', '15', '--dev', 'quiet', '--net-biome', '5', '--seed', '5'], WEAK, 580),
    # (a catwalk and a field in Sky Area)
    ('sky', WALK + ['--net-biome', '2', '--seed', '2'], WEAK, 400),
    # (an Undernet layer's joints and planks, MegaMan at a ramp)
    ('undernet-joints', ['--scene', 'emu', '--net-biome', '5', '--run-depth', '2', '--seed', '4', '--dev', 'quiet'], WEAK, 1000),
    # (Sky Area's catwalks below a stair)
    ('sky-catwalks', ['--scene', 'emu', '--net-biome', '2', '--run-depth', '4', '--seed', '4', '--dev', 'quiet'], WEAK, 1000),
    # (the Undernet's bridges in a maze of them)
    ('undernet-bridges', ['--scene', 'emu', '--net-biome', '5', '--run-depth', '2', '--seed', '4', '--dev', 'quiet'], WEAK, 750),
    # (the Graveyard's slabs and their edges)
    ('graveyard', WALK + ['--net-biome', '4', '--seed', '3'], WEAK, 460),
    # (Seaside Area's boardwalks meeting a platform)
    ('seaside', ['--scene', 'emu', '--net-biome', '1', '--run-depth', '3', '--seed', '11', '--dev', 'quiet'], {}, 300),
    # (the Cybeast Nest and the void beside it)
    ('nest', ['--scene', 'emu', '--run-depth', '19', '--dev', 'quiet', '--net-biome', '7', '--seed', '3'], WEAK, 620),
    # (0.8.0's: a Seaside layer's map whole, its way on one-panel walkways
    # and then on wide bands: f9b915e against 280ec53, --pick 4882961
    # d35a835; and its services at the start, pips on the frame's edge and
    # then rings where they stand: 1ee912d against 5bc7731)
    ('narrow', SEASIDE_4 + ['--dev', 'quiet,mapall', '--input', MAP_HELD], {}, 755),
    ('rings', SEASIDE_4 + ['--dev', 'quiet', '--input', MAP_HELD], {}, 755),
    # (the Net Dealer's word on TenguMan before his arena, its third page)
    ('dealer', ['--scene', 'emu', '--run-depth', '9', '--seed', '1', '--guardian', '8', '--talk', 'shop:430', '--dev', 'quiet',
                '--input', '500:,4:A,100:,4:A,100:,4:A,160:'], {}, 860),
    # (issue #98's identity: the same layer's map whole before and after,
    # its signature the big room the way runs through; build.py's
    # identity-* screenshots are these layers in the game)
    ('identity-central', ['--scene', 'emu', '--net-biome', '0', '--run-depth', '2', '--seed', '1', '--dev', 'quiet,mapall', '--input', MAP_CALLED], {}, 845),
    ('identity-seaside', ['--scene', 'emu', '--net-biome', '1', '--run-depth', '4', '--seed', '2', '--dev', 'quiet,mapall', '--input', MAP_HELD], {}, 755),
    ('identity-sky', ['--scene', 'emu', '--net-biome', '2', '--run-depth', '4', '--seed', '1', '--dev', 'quiet,mapall', '--input', MAP_HELD], {}, 755),
    ('identity-green', ['--scene', 'emu', '--net-biome', '3', '--run-depth', '4', '--seed', '3', '--dev', 'quiet,mapall', '--input', MAP_HELD], {}, 755),
    ('identity-graveyard', ['--scene', 'emu', '--net-biome', '4', '--run-depth', '4', '--seed', '5', '--dev', 'quiet,mapall', '--input', MAP_HELD], {}, 755),
    ('identity-undernet', ['--scene', 'emu', '--net-biome', '5', '--run-depth', '4', '--seed', '1', '--dev', 'quiet,mapall', '--input', MAP_HELD], {}, 755),
    # (issue #106's arrivals: a Sky and an Undernet layer's map whole,
    # MegaMan where he arrived, at the top before; then the arrival in the
    # game, the way he faces, straight down before)
    ('arrival-sky', ['--scene', 'emu', '--net-biome', '2', '--run-depth', '4', '--seed', '1', '--dev', 'quiet,mapall', '--input', MAP_HELD], {}, 755),
    ('arrival-undernet', ['--scene', 'emu', '--net-biome', '5', '--run-depth', '4', '--seed', '1', '--dev', 'quiet,mapall', '--input', MAP_HELD], {}, 755),
    ('arrival-sky-in', ['--scene', 'emu', '--net-biome', '2', '--run-depth', '4', '--seed', '1', '--dev', 'quiet', '--input', ARRIVED], {}, 530),
    ('arrival-undernet-in', ['--scene', 'emu', '--net-biome', '5', '--run-depth', '4', '--seed', '1', '--dev', 'quiet', '--input', ARRIVED], {}, 530),
    # (0.9.0's: a phone held upright, the whole screen at a third of its
    # pixels, a thumb on the D-pad: the picture 960 wide between black bars,
    # then filling the width; the entry's last number shrinks the screen)
    ('phone-upright', ['--scene', 'emu', '--run-depth', '4', '--net-biome', '1', '--seed', '3', '--dev', 'quiet', '--touch',
                       '--size', '1080x2400', '--dpi', '420', '--input', '60:,' + '4:A,6:,' * 20 + '40:',
                       '--taps', '330:315,1881>435,2001'], {}, 348, 3),
    # (0.11.0's: JudgeMan at his arena, the white ball he stood as, then
    # himself; the arrivals moved the layer's layout, so the autopilot
    # reaches the arena at a frame of each build's own, OLD's first)
    ('judgeman', ['--scene', 'emu', '--run-depth', '3', '--seed', '4', '--guardian', '15'], WEAK, (1285, 915)),
    # (0.12.0's one net, issue #82, with BN5's ROM beside BN6's (a name with
    # "bn5" in it): a random battle of BN5's ACDC Area in BN5's engine on the
    # guest core, then in BN6's, MegaMan's Cannon at CanGard; KnightMan
    # guarding ACDC Area, his rocks falling, in either engine)
    ('bn5-battle', ['--scene', 'emu', '--net-biome', 'x0', '--seed', '4', '--dev', 'quiet', '--input', '460:battle'],
     {'CYBERWORLD_AUTOPILOT': '1'}, (800, 880)),
    ('bn5-guardian', ['--scene', 'emu', '--net-biome', 'x0', '--run-depth', '3', '--seed', '3', '--guardian', '28', '--dev', 'quiet'],
     {'CYBERWORLD_AUTOPILOT': '1'}, 1940),
    # (0.16.0's: Options' Audio with a PlayStation pad attached, Vibration
    # new under Sound; a Net Dealer's shelf on seed 3's layer 2, BN5's
    # ACDC Area, with Colonel's Soul held: its fourth chip of his kind)
    ('options-audio', ['--scene', 'title', '--pad', 'playstation', '--input', '60:,4:SELECT,6:,40:,4:DOWN,6:,30:,4:DOWN,6:,30:,4:A,6:,60:'],
     {}, 259),
    ('bn5-soul-shelf', ['--scene', 'emu', '--run-depth', '2', '--seed', '3', '--dev', 'quiet,souls=1', '--talk', 'shop:430',
                        '--input', '500:' + ',4:A,6:,96:' * 9], {}, 1440),
    # (0.17.0's: an act's first layer, seed 1's layer 4, untouched: 0.16.0
    # on the first of its four boxes, this build's MegaMan free after the
    # card; Guardian Data on seed 1's layer 6, A every 87 frames: 0.16.0 on
    # its seventh box, "Let's install it!", this build done after five)
    ('arrival-words', ['--scene', 'emu', '--run-depth', '4', '--seed', '1', '--dev', 'quiet'], {}, 400),
    ('guardian-data', ['--scene', 'emu', '--run-depth', '6', '--seed', '1', '--dev', 'quiet', '--talk', 'reward:300',
                       '--input', '400:,' + '6:A,81:,' * 16], {}, 1060),
    # (ProtoMan's netbattle, seed 7's layer 8: MegaMan placed beside him,
    # his five boxes paged, Yes, OK with no chips; his blow ends 0.16.0's
    # run in RESULT, and leaves this build's MegaMan on the layer at 1 HP
    # with Chaud's word)
    ('protoman-netbattle', ['--scene', 'emu', '--run-depth', '8', '--seed', '7', '--net-biome', '11', '--dev', 'quiet,duels=2',
                            '--input', '300:,' + '4:A,6:,' * 70 + '60:,0:place -124 -160 6,20:,' + '6:A,114:,' * 5 +
                            '150:,6:LEFT,14:,6:A,400:,6:START,4:,6:A,1400:'], {}, (3000, 2800)),
    # (0.17.0's: an End Area layer's map whole, BN5's area 2, its rings and
    # stubs before #245, its rooms drawn as its pads and its way one wide
    # after; LAYER_MAKE moved between them, so the layouts differ; 0.16.0's
    # longer arrival paged too, the map held from frame 1030)
    ('bn5-end-area', ['--scene', 'emu', '--net-biome', 'x2', '--run-depth', '4', '--seed', '2', '--dev', 'quiet,mapall',
                      '--input', '250:' + ',6:A,24:' * 24 + ',60:,40:SELECT'], {}, 1055),
    # (0.19.0's: Options as SELECT on the title opens it, 0.18.1's one list
    # beside this build's Display page, its tabs and BN6's battle staged in
    # its information box)
    ('options-display', ['--scene', 'title', '--input', '60:,4:SELECT,150:'], {}, 210),
    # (Display: 0.18.1's list down to Display, A, its three lines; this
    # build's page as it opens, its scene running; the same for Audio: down
    # to Audio, A against R from Display, its levels and Output; each
    # build's own input, OLD's first)
    ('options-display-page', (['--scene', 'title', '--input', '60:,4:SELECT,40:,4:DOWN,10:,4:A,100:'],
                              ['--scene', 'title', '--input', '60:,4:SELECT,150:']), {}, 210),
    ('options-sound', (['--scene', 'title', '--input', '60:,4:SELECT,40:,4:DOWN,10:,4:DOWN,10:,4:A,70:'],
                       ['--scene', 'title', '--input', '60:,4:SELECT,40:,4:R,94:']), {}, 200),
    # (0.20.0's: the setup after NEW GAME as it opens, one list before and
    # its RUN page under the tabs after; the ROMs screen with BN6's, BN5's
    # and BN4 Red Sun's ROMs in the folder, BN4's cartridge the third)
    ('setup-tabs', ['--scene', 'setup', '--input', '60:'], {}, 100),
    ('launcher-bn4', ['--scene', 'launcher'], {}, 90),
    # 0.21.0 (A)
    # (0.21.0's: the menus on BN4's areas, every ROM read: the Chip Folder
    # on BN4's ACDC Area, a Net Dealer's stock there, and Lan's HP before
    # one of BN4's areas, scrambled in 0.20.0; a guardian's draft, a chat
    # box's list before and the pick's screen after; PET > Library, BN6's
    # own Library before, the run's with a page per game after)
    ('bn4-folder', build.BN4_FOLDER, {}, 760),
    ('bn4-shop', build.BN4_SHOP, {}, 2200),
    ('bn4-home', build.BN4_HOME, {}, 1300),
    ('pick-draft', build.PICK_DRAFT, {}, (824, 640)),
    ('library', ['--scene', 'town', '--seed', '2', '--dev', 'library=3', '--input', build.PET_ROOM + '6:DOWN,6:,6:DOWN,6:,6:A,60:,' +
                 '100:'], {}, 700),
    # 0.21.0 (A) ends
    # (0.21.1's: an area's first layer as the weak autopilot walks it, its
    # layout the same in both: CopyBot Comp's claw gripping a walkway, seed
    # 2; the Underground's teal emblem panels in the Cybeast Nest, seed 3)
    ('copybot-claws', ['--scene', 'emu', '--run-depth', '1', '--dev', 'quiet', '--net-biome', '15', '--seed', '2'], WEAK, 1000),
    ('nest-emblems', ['--scene', 'emu', '--run-depth', '1', '--dev', 'quiet', '--net-biome', '7', '--seed', '3'], WEAK, 550),
    # (Aquarium Comp's glass pads on their pillars, seed 2's second layer;
    # BN4's Undernet's horns behind its catwalks, seed 4)
    ('aquarium-pillars', ['--scene', 'emu', '--run-depth', '1', '--dev', 'quiet', '--net-biome', '12', '--seed', '2'], WEAK, 1000),
    ('bn4-undernet-horns', ['--scene', 'emu', '--run-depth', '1', '--dev', 'quiet', '--net-biome', 'x19', '--seed', '4'], WEAK, 550),
    # (0.22.0's, against 0.21.2: the net climbs: Green's second layer of seed 2 as the weak autopilot walks
    # it, a walkway before and its yellow stair after; CopyBot Comp's, MegaMan placed on the walkway under
    # its railed ladder, a claw there before)
    ('green-stairs', ['--scene', 'emu', '--run-depth', '2', '--seed', '2', '--net-biome', '3', '--dev', 'quiet'], WEAK, 400),
    ('copybot-ladder', ['--scene', 'emu', '--run-depth', '2', '--seed', '2', '--net-biome', '15', '--dev', 'quiet', '--input',
                        build.N22_ARRIVE + '0:place 268 -124 7,40:'], {}, 500),
    # (RoboDog Comp's first layer, seed 1: a one-wide walkway beside the room, then wide floor; BN4's ACDC
    # Area, seed 4: scraps, then its framed squares; its road to a square, worn and stepped, then two
    # panels wide; BN5's Oran Area, seed 3: narrow knots, then one floor; Nebula Area, seed 3: cobbles round
    # a plate, then the plate to its rim)
    ('robodog-walkways', build.n22_walk(8, 1, dev='quiet'), WEAK, 350),
    ('bn4-acdc-rooms', build.n22_walk('x15', 4, dev='quiet'), WEAK, 350),
    ('bn4-acdc-ways', build.n22_walk('x15', 4, dev='quiet'), WEAK, 500),
    ('bn5-oran-hubs', build.n22_walk('x4', 3, dev='quiet'), WEAK, 800),
    ('bn5-nebula-plates', build.n22_walk('x3', 3, dev='quiet'), WEAK, 350),
    # (the guardian's gate: Central Area's third layer of seed 4, its map whole, the way bending in the
    # antechamber before and running straight onto the bridge after)
    ('gate-line', ['--scene', 'emu', '--run-depth', '3', '--seed', '4', '--net-biome', '0', '--dev', 'quiet,mapall', '--input',
                   build.N22_ARRIVE + '30:,240:SELECT,40:'], {}, 700),
    # (holes in the floor, the fix alone on a layer both builds lay alike: Robot Control Comp's first layer
    # of seed 3, the exit pad's far corner cut off before #582 and whole after it: 8fa8801f3 against
    # 3761e87f2, `before_after.py 8fa8801f3 --old-label before --new-ref 3761e87f2 --new after robot-hole`)
    ('robot-hole', build.n22_walk(11, 3), WEAK, 1440),
    # (0.22.1's, against 0.22.0: a dark layer's board with BN6's ROM alone, seed 5's fifth layer, Lan's
    # briefing paged and MegaMan placed beside a dark panel, facing it: clean floor and a guardian on it
    # before, the dark panels, the lit one he faces and the DarkHole after)
    ('dark-panels', ['--scene', 'emu', '--seed', '5', '--run-depth', '5', '--dev', 'dark,quiet', '--input',
                     '150:,' + '6:A,20:,' * 30 + '60:,0:place 20 12 5,200:'], {}, 1080),
    # (0.22.1's fixes, each one scripted run in both builds, frame for frame alike up to what the fix changed
    # (build.py's N221_*): the next run's first battle after a deletion in a liberation's, issue #669, "TURN 1
    # START!" before and "BATTLE START!" after; the Pack after a Chip Trader's trade of Cannon, HiCannon and
    # M-Cannon, two of the three still there before; a second run's RESULT, one virus deleted in each run, 2
    # before and 1 after; the Library's row of a chip AsterLand's Chip Trader just gave, unknown before)
    ('liberation-rules', build.N221_LIBERATION, {'CYBERWORLD_AUTOPILOT': '1'}, 4840),
    # (a quit as a layer's exit was taken, build.py's SCREENSHOT_PREP of this name run by each build first: the
    # CONTINUE on layer 2 from its start before, on layer 3 after)
    ('quit-layer-exit', ['--scene', 'title', '--input', build.N22_CONTINUE + '400:'], {}, 520),
    ('trader-pack', build.N221_TRADER, {}, 1530),
    ('result-next-run', build.N221_TWO_RUNS, {}, 4740),
    ('library-found', build.N221_LIBRARY, {}, 2715),
    # (issue #682: BN6's flag for MegaMan in the PET cleared by the dev step with Lan free in his room, then R at
    # his PC: "MegaMan isn't in the PET..." before, Lan's HP after)
    ('jackin-pet', ['--scene', 'town', '--seed', '2', '--input',
                    '40:,' + '4:A,6:,' * 46 + '30:,0:flags 5917 5917 0,30:,0:place -40 -8 7,10:,6:R,400:'], {}, 720),
    # (0.24.0's, issue #864: the JACK-IN SETUP of a new profile at its Folder row, Right pressed: one folder and
    # every shut one's deed listed before, the shelf turned to Blade after, locked with its hint)
    ('setup-folder', ['--scene', 'setup', '--input', build.N24_SHELF + '6:RIGHT,10:,80:'], {}, 206),
    # (0.25.0's: Lan's HP from one spot, its people in one row along the back wall and the gate alone at the front
    # right; the JACK-IN SETUP at its new FORM row; the RUN page's Seed row (two rows further down in 0.25.0); a dark
    # layer's board in BN5's look, a drip under its face's corner (BN5's ROM beside BN6's))
    ('lans-hp', build.HP_7 + ['--dev', 'lab,viruses=2', '--input', build.HP_PAGED + '0:place -44 -22 7,30:'], {}, 1229),
    ('setup-form', ['--scene', 'setup', '--input', '60:,' + '6:DOWN,20:,' * 3], {}, 132),
    ('setup-seed', (['--scene', 'setup', '--input', '60:,' + '6:DOWN,20:,' * 4],
                    ['--scene', 'setup', '--input', '60:,' + '6:DOWN,20:,' * 6]), {}, (158, 210)),
    ('bn5-board-drips', ['--scene', 'emu', '--run-depth', '5', '--seed', '7', '--dev', 'dark,quiet', '--input',
                         '300:,' + '4:A,16:,' * 60 + '0:place 48 -87 1,30:'], {}, 1525),
]
# (0.23.0's fixes, against 0.22.2, each the course of its fix's scenario to the moment that shows it: name, START,
# STEPS (or OLD's and NEW's), the ROMs it NEEDS beside BN6's. Their 0.22.2 is built with #705's dev switch and step
# picked, not its fix:
# `before_after.py v0.22.2 --new 0.23.0 --pick cf76af64e:src/dev/devtools.c,src/dev/devtools.h,src/emu/bn6_chips.h,`
# `src/director/director_by.c bn4-firehit guardian-slide liberation-body`)
# (FireHit1 D at a Mettaur2 of 80 HP held in MegaMan's row, BN4's ROM beside BN6's (tests/scenarios/battle_champy.py),
# the frame its punch lands: no Champy and 80 before #693, Champy's punch and the HP falling after)
FIREHIT = [
    ('do', 'chip 107 D 29; foes 02@52'),
    ('until', 'drawn~107D', 900),
    ('repeat', 'press A; wait 10', 'handpicks=1'),
    ('do', 'press START; wait 10; press A'),
    ('until', 'hand=1', 600),
    ('until', 'custom>=20', 900),
    ('do', 'status paralysis 600'),
    ('do', 'press A; wait 30; press A; wait 8'),   # (the first A falls in MegaMan's flinch)
]
# (SlipRunr's slide into HeatMan's arena, issue #697 (tests/scenarios/battle_guardian_slide.py), at his first words:
# MegaMan on HeatMan's own spot before, at his place beside him after)
SLID = [
    ('do', 'wait 150; mash A 300; wait 20'),
    ('do', 'by arena; wait 60'),
    ('repeat', 'press A; wait 40', 'chat=closed'),
    ('do', 'by arena; wait 5; hold AHEAD+B 4'),
    ('until', 'chat=open', 600),
    ('do', 'wait 60'),
]
# (a dark layer's board left with Colonel in play by the dev menu's Next layer, issue #696 (tests/scenarios/
# liberation_body.py), BN5's ROM beside BN6's: Colonel's body on the next layer before, MegaMan's after)
NEXT_AS_COLONEL = [
    ('until', 'board=talk', 1200),
    ('repeat', 'press A; wait 20', 'board=move', 40),
    ('do', 'press R; wait 10'),
    ('repeat', 'press A; wait 20', 'inplay=Colonel', 40),
    ('repeat', 'press A; wait 20', 'board=move', 40),
    ('do', 'hold SELECT 4; hold SELECT+R 4; wait 6; ' + 'press DOWN; ' * 7 + 'press A; wait 6'),
    ('until', 'layer=6', 1200),
    ('until', 'where=layer', 1200),
    ('do', 'wait 20'),
]
PLAYS = [
    ('bn4-firehit', 'layer --seed 15 --net-biome 0 --dev god,quiet,hp=2000', FIREHIT, ('bn4',)),
    ('guardian-slide', '--scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet,sliprun', SLID, ()),
    ('liberation-body', '--scene emu --seed 5 --run-depth 5 --dev dark,souls=1', NEXT_AS_COLONEL, ('bn5',)),
]
# 0.24.0 (media b)
# (0.24.0's fixes against 0.23.0, each one scripted run of build.py's (N24B, its SCREENSHOTS) in both builds: seed
# 4's second layer's Security Cube, over its panel's edge before and on its middle after (#735); GolmHit1 with
# MegaMan turned left on a Surrounded field, the fist behind him before and on the foe he faces after (#838);
# CosmoMn SP's card in Folder Edit, 6544 before and 80 after (#835); ColonelDS's row in the Pack, nine letters and
# the next row a cell late before, ColonlDS after (#732); HubBatc's card, ColForce's picture before and BN6's blank
# after (#731). A name with bn5 runs on the whole ROM folder.)
def n24b(name, shot=-1):
    _, args, shots, env = build.N24B[name]
    return args, env, shots[shot][0]


SCENES += [
    ('security-cube', next(e for e in build.SCREENSHOTS if e[0] == 'lock-cube')[1], {}, 660),
    ('golmhit-turned', *n24b('golmhit-turned-left')),
    ('bn5-cosmoman-card', *n24b('card-cosmoman-sp')),
    ('bn5-colonelds-pack', *n24b('pack-colonlds')),
    ('hubbatc-card', *n24b('card-hubbatc')),
    # (0.27.0 against 0.26.0: isometric cyberworld minimap, reworked Cause of Defeat RESULT summary,
    # polished lifted-logo title menu, CopyBot Comp pads & ring spikes off floor)
    ('minimap-27', ['--scene', 'emu', '--net-biome', '2', '--run-depth', '4', '--seed', '1', '--dev', 'quiet,mapall',
                    '--input', MAP_HELD], {}, 755),
    ('summary-result-27', ['--scene', 'summary', '--run-depth', '4'], {}, 80),
    ('title-menu-27', ['--scene', 'title', '--input', '60:,6:START,40:'], {}, 100),
    ('copybot-tiles-27', ['--scene', 'emu', '--net-biome', '15', '--run-depth', '2', '--seed', '104912', '--dev', 'quiet',
                          '--input', ARRIVED], {}, 530),
]
# (0.27.0 fix #1098: Library scrolled to row 111 of BN6 StdChip — blank icons & card art before, crisp after)
LIB_SCROLL = [
    ('do', 'wait 40; mash A 460; wait 30'),
    ('repeat', 'press START; wait 40', 'screen=pet'),
    ('repeat', 'press DOWN; wait 6; press DOWN; wait 6; press A; wait 60', 'screen=library', 3),
    ('do', '; '.join(['press DOWN; wait 4'] * 110) + '; wait 20'),
]
PLAYS += [
    ('library-cache-27', '--scene town --seed 2 --dev library=1', LIB_SCROLL, ()),
]
# (0.28.0's scenery: a layer's arrival, its words paged, the same seed in both builds; Undernet Zero's rim clamps
# and corner pins, Aquarium Comp's starfish by the purple Mystery Data, and BN5's Nebula plates and SciLab's
# nested circuits, whose layouts were learnt anew)
SCENES += [
    ('undernet-zero-rims-28', ['--scene', 'emu', '--net-biome', '6', '--seed', '8', '--run-depth', '8', '--dev', 'quiet',
                               '--input', ARRIVED], {}, 530),
    ('aquarium-starfish-28', ['--scene', 'emu', '--net-biome', '12', '--seed', '2', '--run-depth', '2', '--dev', 'quiet',
                              '--input', ARRIVED + ',0:by purple,30:'], {}, 560),
    ('bn5-nebula-plates-28', ['--scene', 'emu', '--net-biome', 'x3', '--seed', '1', '--dev', 'quiet', '--input', ARRIVED], {}, 530),
    ('bn5-scilab-circuits-28', ['--scene', 'emu', '--net-biome', 'x1', '--seed', '3', '--dev', 'quiet', '--input', ARRIVED], {}, 530),
]
# (0.28.0's fixes against 0.27.0, each the course of its fix's scenario without the expects: the Battle Lab's
# foes after a first loss to HeatMan (tests/scenarios/battle_guardian_deleted.py), the roster empty before #1144 and
# HeatMan V1 ready after; the builder's FOES page as build.py's lab-build leaves it, versions and records in their own
# columns after; A at Rush's gap with RushFood and BN6's default reach (tests/scenarios/layer_locks.py's
# rush-gap-bn6-plus-x), nothing before #1131 and Rush after; the walk into HeatMan's arena shopped and at full HP
# (tests/scenarios/battle_guardian_warned.py), his card with no word before and MegaMan's after)
LAB_AFTER_LOSS = [
    ('until', 'battle=guardian', 4000),
    ('until', 'scene=title', 8000),
    ('repeat', 'press A; wait 40', 'page=records'),
    ('repeat', 'press A; wait 40', 'title=start'),
    ('restart', '--scene home --run-depth 7 --seed 3'),
    ('until', 'chat=open', 900),
    ('repeat', 'mash A 60', 'chat=closed', 20),
    ('until', 'held=none', 600),
    ('do', 'lab open; wait 60; press RIGHT; wait 20; press A; wait 20; press A; wait 60'),
]
RUSH_EDGE = [
    ('do', 'wait 150; mash A 300; wait 20'),
    ('repeat', 'mash A 60; wait 30', 'chat=closed'),
    ('until', 'screen=map', 600),
    ('do', 'by gap; wait 10; hold AHEAD 30; wait 10; press A; wait 60'),
    ('repeat', 'press A; wait 30', 'held=none', 20),
    ('do', 'hold AHEAD 40; wait 10'),
]
GUARDIAN_WARNED = [
    ('do', 'wait 300'),
    ('do', 'flags 0x144F 0x144F 1'),
    ('repeat', 'wait 8', 'talk=director|card=title', 400),
    ('do', 'wait 20'),
]
SCENES += [
    ('lab-foes-28', build.LAB_BUILD, {}, 1000),
    # (#1179: seed 4's fourth layer, which holds a Virus Battler, with the Relay asked for (--dev relay), its map whole:
    # the Relay's Mr.Prog on it too before, kept off after)
    ('relay-off-battler', ['--scene', 'emu', '--run-depth', '4', '--seed', '4', '--dev', 'relay,quiet,mapall', '--input', MAP_HELD],
     {}, 755),
]
PLAYS += [
    ('lab-after-a-loss', 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev fragile,quiet',
     LAB_AFTER_LOSS, ()),
    ('rush-at-the-edge', 'CYBERWORLD_STATE_POS=1 --scene emu --run-depth 2 --seed 1 --net-biome 1 --dev quiet,settings,pieces=2 '
     '--talk rushfood:10', RUSH_EDGE, ()),
    # (#1118: a party's core with a folder of Invisibl * (tests/scenarios/party_blank_chips.py), its first Custom
    # screen: blank chip 389 before, Invisibl * after)
    ('party-carried-chips', 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --dev quiet,folder=177,partycore=2,partybot=1',
     [('until', 'partycustom=chips', 3000), ('do', 'wait 40')], ()),
    ('guardian-warned', 'CYBERWORLD_AUTOPILOT=1 --scene emu --seed 3 --run-depth 3 --guardian 1 --dev onehit,quiet',
     GUARDIAN_WARNED, ()),
]
# (--clips: the same walk in both builds as moving pictures, OLD's on the
# left, docs/clips/NAME.webm, .mp4, .png and .gif (build.py's README_GIFS
# names its rate); 0.21.1's: an area's first layer as the weak autopilot
# walks it, its layout the same in both and its floors drawn anew; the
# Undernet's to where its fire bowls burn)
AREA_1 = ['--scene', 'emu', '--run-depth', '1', '--dev', 'quiet']
# name, game options, environment, first and last frame
WALKS = [
    ('compare-bn4-park', AREA_1 + ['--net-biome', 'x17', '--seed', '4'], WEAK, 240, 540),
    ('compare-bn4-countries', AREA_1 + ['--net-biome', 'x18', '--seed', '4'], WEAK, 280, 580),
    ('compare-bn5-acdc', AREA_1 + ['--net-biome', 'x0', '--seed', '4'], WEAK, 300, 560),
    ('compare-sky', AREA_1 + ['--net-biome', '2', '--seed', '2'], WEAK, 520, 760),
    ('compare-seaside', AREA_1 + ['--net-biome', '1', '--seed', '11'], WEAK, 640, 900),
    ('compare-undernet', AREA_1 + ['--net-biome', '5', '--seed', '4'], WEAK, 680, 940),
    # (0.21.2's: AquaNdl1 C thrown at BN5's CanGard and Cactikil and BN4's
    # Walla, issue #523: nothing found before, a needle on each after)
    ('compare-bn5-aquandl', ['--scene', 'emu', '--net-biome', '0', '--run-depth', '4', '--seed', '4', '--dev', 'quiet,god', '--input',
                             '300:,' + '4:A,26:,' * 20 + '0:chip 61 C 30,0:foes 200@41/272@52/2d2@63,270:,6:A,30:,6:START,14:,6:A,200:,6:A,300:'],
     {}, 1390, 1560),
]
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'


def old_binary(tag, picks=()):
    """OLD's host binary, built in a worktree of its tag the first time (the
    commits `picks` applied to it first, where it lacks them)."""
    tree = os.path.join(ROOT, '.build', 'before', tag)
    binary = os.path.join(tree, 'build', 'host', 'cyberworld')
    if not os.path.exists(binary):
        if not os.path.exists(tree):
            subprocess.run(['git', '-C', ROOT, 'worktree', 'add', '--detach', tree, tag], check=True)
        for pick in picks:
            sha, _, paths = pick.partition(':')
            if not subprocess.run(['git', '-C', tree, 'merge-base', '--is-ancestor', sha, 'HEAD']).returncode:
                continue
            if not paths:
                subprocess.run(['git', '-C', tree, 'cherry-pick', '--no-commit', sha], check=True)
                continue
            diff = subprocess.run(['git', '-C', ROOT, 'diff', f'{sha}^', sha, '--', *paths.split(',')], check=True,
                                  capture_output=True).stdout
            subprocess.run(['git', '-C', tree, 'apply'], input=diff, check=True)
        subprocess.run([sys.executable, os.path.join(tree, 'build.py'), 'host'], check=True)
    return os.path.relpath(binary, ROOT)


def prepared(binary, args, env, frames):
    """The run a scene needs before it (build.py's SCREENSHOT_PREP of its name: a run quit, for a scene of its
    CONTINUE), by `binary` in the scene's data folder, on BN6's ROM alone: nonzero if it failed."""
    saved = {k: os.environ.get(k) for k in env}
    os.environ.update(env)
    try:
        return build.docker(binary, '--headless', '--rom-dir', '/rom', '--data-dir', '/src/.build/before/shot/data', *args,
                            '--frames', str(frames), mounts=build.docs_rom_mounts())
    finally:
        for k, v in saved.items():
            if v is None:
                os.environ.pop(k, None)
            else:
                os.environ[k] = v


def frame(binary, args, env, at, out, whole=0):
    """Frame `at` of a headless run of `binary` (relative to ROOT), the game's 240 x 160;
    or with `whole`, the whole screen (--screen-shot: the touch controls on it), shrunk by it.
    A scene named as one of build.py's SCREENSHOT_PREP has that run before it, by the same binary.
    On BN6's ROM alone, but a scene named for BN5 or BN4 (`out`, build.whole_rom_folder) or the ROMs screen with
    the whole folder."""
    from PIL import Image
    import pil_nearest  # noqa: F401,E402  (Pillow's nearest resize kept working: tools/pil_nearest.py)
    tmp = os.path.join(ROOT, '.build', 'before', 'shot')
    shutil.rmtree(tmp, ignore_errors=True)
    os.makedirs(os.path.join(tmp, 'data'))
    for session in build.screenshot_sessions(out):
        if prepared(binary, *session):
            sys.exit(f'{out}: the run before it failed')
    saved = {k: os.environ.get(k) for k in env}
    os.environ.update(env)
    try:
        code = build.docker(binary, '--headless', '--rom-dir', '/rom', '--data-dir', '/src/.build/before/shot/data', *args,
                            '--frames', str(at + 1), '--screen-shot' if whole else '--shot', f'{at}:/src/.build/before/shot/f.bmp',
                            mounts=build.docs_rom_mounts(bn5=build.whole_rom_folder(out) or out.startswith('launcher')))
    finally:
        for k, v in saved.items():
            if v is None:
                os.environ.pop(k, None)
            else:
                os.environ[k] = v
    if code:
        sys.exit(f'{out}: the run failed')
    im = Image.open(os.path.join(tmp, 'f.bmp')).convert('RGB')
    w, h = im.size
    if whole:
        return im.resize((w // whole, h // whole), Image.LANCZOS)
    return im.crop(((w - 240) // 2, (h - 160) // 2, (w + 240) // 2, (h + 160) // 2))


def played(binary, name, start, steps, needs):
    """The frame a course of tools/scenarios.py's steps ends on, played by `binary` (relative to ROOT) from START
    (tools/cw.py's) on BN6's ROM and those `needs` names, the game's 240 x 160."""
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    import cw_pictures as pics
    import scenarios
    scenarios.cw.BIN = os.path.join(ROOT, binary)
    roms = scenarios.have_roms()
    if any(n not in roms for n in ('bn6', *needs)):
        sys.exit(f'{name}: it needs the ROMs of BN6 and {", ".join(needs)} in {scenarios.play.ROM_DIR}')
    h = os.path.join(ROOT, '.build', 'before', 'play')
    shutil.rmtree(h, ignore_errors=True)
    os.makedirs(h)
    at, step = 0, ('start', start)
    try:
        folder = scenarios.rom_folder(roms, needs)
        state, _ = scenarios.start(h, start, True, folder)
        for at, step in enumerate(steps, 1):
            state, _ = scenarios.step_run(h, step, state, {}, folder)   # (a restart takes the ROMs too)
        _, _, shots, _, _ = scenarios.cw.batch(h, 'shot', record=False)
        return pics.game(pics.load(shots[-1][1]))
    except scenarios.Failed as e:
        sys.exit(f'{name} by {binary}: step {at} {step!r}: {e.args[0]}\n' + (e.args[1] if len(e.args) > 1 else ''))
    finally:
        scenarios.play.stop(h)


def frames(binary, args, env, first, last, out):
    """Every second frame from `first` to `last` of a headless run of `binary`,
    the game's 240 x 160 each (30 a second, as build.py's clips); its ROM
    folder as frame()'s."""
    from PIL import Image
    import pil_nearest  # noqa: F401,E402  (Pillow's nearest resize kept working: tools/pil_nearest.py)
    tmp = os.path.join(ROOT, '.build', 'before', 'clip')
    shutil.rmtree(tmp, ignore_errors=True)
    os.makedirs(os.path.join(tmp, 'data'))
    saved = {k: os.environ.get(k) for k in env}
    os.environ.update(env)
    try:
        code = build.docker(binary, '--headless', '--rom-dir', '/rom', '--data-dir', '/src/.build/before/clip/data', *args,
                            '--frames', str(last + 1), '--shot-range', f'{first}:{last}:/src/.build/before/clip/f',
                            mounts=build.docs_rom_mounts(bn5=build.whole_rom_folder(out)))
    finally:
        for k, v in saved.items():
            if v is None:
                os.environ.pop(k, None)
            else:
                os.environ[k] = v
    if code:
        sys.exit(f'{out}: the run failed')
    ims = []
    for f in range(first, last + 1, 2):
        im = Image.open(os.path.join(tmp, f'f{f:05d}.bmp')).convert('RGB')
        w, h = im.size
        ims.append(im.crop(((w - 240) // 2, (h - 160) // 2, (w + 240) // 2, (h + 160) // 2)))
    return ims


def walk_clip(old, new, old_label, new_label, name, args, env, first, last):
    """docs/clips/NAME.*: the same walk in OLD and in NEW, side by side under
    their versions (build.sheet), encoded as build.py's clips are."""
    tmp = os.path.join(ROOT, '.build', 'before', 'clip-png')
    shutil.rmtree(tmp, ignore_errors=True)
    os.makedirs(os.path.join(tmp, 'png'))
    out = os.path.join(ROOT, 'docs', 'clips')
    both = zip(frames(old, args, env, first, last, name), frames(new, args, env, first, last, name))
    n = 0
    for n, (a, b) in enumerate(both):
        im = build.sheet([[(a, old_label), (b, new_label)]])
        if n == 0:
            im.save(os.path.join(out, f'{name}.png'), optimize=True)
        im.save(os.path.join(tmp, 'png', f'{n:05d}.png'))
    if build.encode_clip(name, tmp, out, n + 1, im.size, True):
        sys.exit(f'{name}: ffmpeg failed')


def pair(old, new, old_label, new_label):
    """Both frames at 2x with whole pixels (a whole screen as it came), each under its version."""
    from PIL import Image, ImageDraw, ImageFont
    import pil_nearest  # noqa: F401,E402  (Pillow's nearest resize kept working: tools/pil_nearest.py)
    gap, bar = 8, 30
    if old.size == (240, 160):
        old, new = old.resize((480, 320), Image.NEAREST), new.resize((480, 320), Image.NEAREST)
    w, h = old.size
    im = Image.new('RGB', (2 * w + gap, bar + h), (16, 24, 40))
    d = ImageDraw.Draw(im)
    font = ImageFont.truetype(FONT, 18) if os.path.exists(FONT) else ImageFont.load_default()
    for i, (frame_im, label, colour) in enumerate(((old, old_label, (170, 180, 200)), (new, new_label, (120, 248, 255)))):
        x = i * (w + gap)
        im.paste(frame_im, (x, bar))
        d.text((x + w // 2, bar // 2), label, fill=colour, font=font, anchor='mm')
    return im


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('old', help='the release to compare with, its tag (v0.5.3), or a commit')
    ap.add_argument('--new', default='now', help="this build's label (0.6.0)")
    ap.add_argument('--old-label', help="OLD's label (its tag without the v)")
    ap.add_argument('--new-ref', help='a commit to build as NEW, in place of this build')
    ap.add_argument('--pick', action='append', default=[], help='a commit applied to an older tree before it is built')
    ap.add_argument('--clips', action='store_true', help='the walks (WALKS) as moving pictures in docs/clips, not the scenes')
    ap.add_argument('names', nargs='*', help='scenes (all)')
    a = ap.parse_args()
    old = old_binary(a.old, a.pick)
    new = old_binary(a.new_ref, a.pick) if a.new_ref else os.path.join('build', 'host', 'cyberworld')
    if not os.path.exists(os.path.join(ROOT, new)):
        sys.exit('build this build first: python3 build.py host')
    if a.clips:
        for name, args, env, first, last in WALKS:
            if not a.names or name in a.names:
                walk_clip(old, new, a.old_label or a.old.lstrip('v'), a.new, name, args, env, first, last)
        return
    out = os.path.join(ROOT, 'docs', 'screenshots')
    for name, args, env, at, *whole in SCENES:
        if a.names and name not in a.names:
            continue
        path = os.path.join(out, f'compare-{name}.png')
        old_at, new_at = at if isinstance(at, tuple) else (at, at)
        old_args, new_args = args if isinstance(args, tuple) else (args, args)
        pair(frame(old, old_args, env, old_at, name, *whole), frame(new, new_args, env, new_at, name, *whole), a.old_label or a.old.lstrip('v'),
             a.new).save(path, optimize=True)
        print('compared', name)
    for name, start, steps, needs in PLAYS:
        if a.names and name not in a.names:
            continue
        old_steps, new_steps = steps if isinstance(steps, tuple) else (steps, steps)
        pair(played(old, name, start, old_steps, needs), played(new, name, start, new_steps, needs), a.old_label or a.old.lstrip('v'),
             a.new).save(os.path.join(out, f'compare-{name}.png'), optimize=True)
        print('compared', name)


if __name__ == '__main__':
    main()
