---
type: Feature
title: "The board's HP as BN5's, as built"
description: "The board's HP as BN5's: digits under units, the Darkloid's HP carried into and out of his battle and kept in `run.lib`, and his heal, a tenth of his max per dark panel round him."
tags: [game, liberation, bn5]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-06T19:40:00Z }
---

# The board's HP as BN5's, as built (25 October 2026)

**BN5's rules, read in its ROM and played in romlab** (mission 1;
`src/emu/bn5_liberation.h`, [ROM data](../../../rom/overview.md)'s row): each board unit
keeps its HP, its max and the HP its digits show. The digits stand under
every unit in play but the Navi in play (his HP is the HP box's): white,
8x16 (BN5's HP digits), centred on the unit's place on the floor, their
top there; the HP shown steps 4 a frame toward the HP. A unit fought
lends its battle's marked enemy its HP and max as the enemy spawns, and
takes back the HP that enemy has as the battle ends, so one not deleted
keeps on the board what its battle left (one left at none by a battle
not won gets a quarter of its max). The Darkloid heals as his turn
begins, as DARKLOID PHASE's band closes, where his HP is below his max
and dark panels stand round him: a tenth of his max for each (dark, an
item's, a DarkHole, his ring: BN5's weights), his max at most, the
digits with it at once; rising lines over him (list 7's 120, in the
palette its variant names) with sound 0x8A, then 20 frames before his
turn goes on. (The guides' "100 a panel" is a tenth of a 1000 HP
Darkloid's.) A Navi's rest heals by BN5's story's progress, a fifth of
his max on mission 1 to a half (its ROM); ours is the guides' half.

**On our board** (`liberation.c`, `liberation_battle.c`,
`liberation_turn.c`, `liberation_pieces.c`, `liberation_draw.c`):

- **The Darkloid's HP is the board's**: his own battle's (the version
  make_boss gives him) as the board begins, kept across a CONTINUE
  (`run.lib`, its note `CLB3`), shown under him in BN5's digits, rolled
  as BN5 rolls them, hidden under a chat box. His battle begins from it:
  the director gives his object the board's HP as it is first in play,
  his max his own (BN6's MaxHP, as BN5 gives the board's max), and
  reads his HP each frame of it; a battle that leaves him standing
  leaves the board that HP.
- **His heal** is BN5's, at the start of his turn in the Darkloids'
  phase, its effect and sound BN5's, read from its ROM, then BN5's wait.
- **The guardians show no HP**: our guardians' battles are the act's
  viruses, not one foe of theirs, so they have none to keep.

His battle times up at three turns as every liberation battle does (The
battle's field, as BN5's), so a battle that leaves him standing leaves
the board his HP, his heal comes into play, and the next battle with him
begins from what he has; so do the team's strikes (stage 3: ShadowMan's
SneakAttack) and the BonusPanel's Major Hit, a fifth of his max.
`--dev libhp=N` begins him at N HP to see them.

**Checked:** BN5 and ours side by side (the pull request's pictures):
the digits under BlizzardMan and a guardian in BN5, under the Darkloid
on our board; the heal with `--dev dark,god,onehit,libhp=100` (seed 1,
depth 5): 100 to 660 at once (his ring's eight dark, 70 each, frame
2266), BN5's lines over him in its purple, 700 the next phase;
`test_liberation_heal` (the weights, the cap, none at full HP or with
none dark round him); the autopilot through seed 1's board to its exit.

## The Darkloid's HP by act (December 2026, issue #1023)

A player's report (issue #1023: "the boss having high HP") measured
against BN5's own and against play; reasoned with the game-design skill.
The dialectic is the board's own, BN5's: race the par or play the board
safe; the loop layer the act, the board its climax at the fork's dark
way; the patterns a boss as a tempo check (his HP the clock a team
races, never a wall) and an honest telegraph (the par the briefing names
is one a well-built run can make).

**BN5's own, read in its ROM** (`python3 tools/liberation_bn5.py
--darkloids`, numbers only: each mission's Darkloid's battles by dark
level, `BN5_LIB_PTR_UNIT_BATTLES`, each a record of `BN5_LIB_BATTLES`
whose marked enemy is the Darkloid at a version, his HP in
`BN5_ENEMY_STATS`):
missions 1 to 5 fight each Darkloid at his V1, BlizzardMan 400 (mission
1), ShadeMan 600 (2), CloudMan 700 (3), CosmoMan 1000 (5); missions 7 to
9 at his V3, ShadeMan 1200, CloudMan 1300, CosmoMan 1500. (Missions 4 and
6, Dark MegaMan and Dark Colonel, are not among ours.) Over BN5's par and
team that is 19 to 29 HP a phase a Navi: mission 1 400 over 7 phases and
2 Navis, 29; mission 2 22; mission 3 19; mission 5 22.

**Ours before:** the Darkloid's battle took the act's guardian band
(600-700 at act 2, 800-1000 at 3, 1000-1300 at 4), a whole fight's HP
for a battle that times up at three turns. And the planner set the par
as if each battle with him deleted him four times in five whatever his
HP, so the par named a board a run could not make. Measured in play
(`--dev dark,god,libwipe`, the autopilot with the starting folder, seed
1, the run's own Darkloid CloudMan): at act 2, 700 HP, a three-turn
battle took 0 to 160 off him (60 the median of 14), his heal by the dark
round him gave it back each phase and he was never deleted; at act 3,
900 HP, 40 to 290 (100 the median), the same. That is the floor (the
autopilot plays a weaker hand than a player and fights him with his ring
dark), but it is the report's slog.

**Ours now** (`liberation_darkloid.c`, `board_hp`): his
battle keeps the act's version (his attacks), and his HP on the board is
his own held under BN5's at the act's missions: 500 at act 2, 700 at 3,
1000 at 4, 1200 at 5, 1500 at 6, his own where it is less, later cycles'
his own. A well-built run's three-turn battle is taken to be two fifths
of that (200, 280, 400: about what a hand of the act's chips lands on a
Navi who dodges), so he falls in two or three battles once his ring is
freed, and his heal (a tenth for each dark panel round him) makes freeing
it the climax's first half. The planner plays exactly that
(`liberation_plan.c`, `DARKLOID_BITE`): his HP a share of his max, each
battle taking two fifths of it (three in five to seven in five of that,
less three hundredths for each dark panel round him), his heal as his
turn begins, the ring freed before he is fought, the siege (the ring
freed, the rests between his battles) counted as the board's beat ([The
quality bar](../quality-bar.md)'s first rule).

| Act | His HP before (BN5's four, the act's version) | Now | BN5's at the act's missions | Par alone before / now | Par, BN5's team before / now | HP a phase a Navi before / now (BN5's) | Places |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 2 | 600-700 | 500 | 400 | 11 / 17 | 7 / 10 | 50 / 25 (29) | 2 |
| 3 | 900-1000 | 700 | 600-700 | 13 / 18 | 8 / 9 | 42 / 26 (19-22) | 3 |
| 4 | 1000-1300 | 1000 | 1000 | 15 / 24 | 7 / 8 | 43 / 31 (22) | 4 |

(Pars from `test_liberation_board` and `test_liberation_team`, the
median board's; a team of Cross Navis par 7, 10, 9, was 6, 7, 7. A lone
MegaMan's par is long because the planner rests him between the
Darkloid's battles, a fifth of his HP a Pass; a player's chips heal him
in battle, so his own is shorter. Boards kept: 118 of 120 alone at acts 2
to 4. The
team's places stay BN5's, decision 10, and a run on BN6's ROM alone now
brings its Crosses: [The Cross Navis and the team
picked](cross-navis-team.md), Without BN5's ROM.)

`--dev libwipe` wins every battle of a board at once but the Darkloid's,
so his fights alone are played and measured (`unit 0 left at N HP` in
the debug log, each battle's).

**Open: acts 5 and 6.** `--dev dark`'s alone (a run meets acts 2 to 4),
to be tuned for teams (decision 5). MegaMan alone keeps 61 of their 80
boards (46 before; 33 while the siege's rests still counted as dead
phases, so `test_liberation_board`'s half stands), the rest rejected as
unwon (a lone MegaMan sieging a Darkloid who reaches three panels) and
for dead phases; with BN5's teams 7 of 32 (8 before), rejected for a
barrier with no place (code 4, 96 and 96 tries) and for dead phases
(101 and 136): the board's generation, a lane of its own.

**Left:** a guardian's own HP (BN5's guardian battles' marked enemy not
traced: which of its battle's enemies the record marks); the rest's heal
by BN5's table (a game-design call: ours is the guides' half); the HP
box and the team's digits with stage 3.

## A Surrounded battle by act (December 2026, issue #1023)

The report: the autopilot cannot win act 5's Surrounded battle (seed 1,
depth 14, `--dev dark,god`, a dark panel of level 3): four foes, one on
the left and three BigBrute on the right, 490 HP in three turns, and
without `god` MegaMan, at 100 HP, deleted. Judged against BN5's own
Surrounded battles and the act's.

**BN5's own, read in its ROM** (`python3 tools/liberation_bn5.py
--surrounded`, numbers only: each mission's dark panels' battles by
level, the mission record's pointer 7, eight battles a level, each a
record of `BN5_LIB_BATTLES`, its viruses' HP from `BN5_ENEMY_IDS` and
`BN5_ENEMY_STATS`, before BN5 raises them for MegaVirs, GigaVirs or the
game's level). The viruses' HP of a battle summed, its median over the
mission's eight (the range in brackets):

| Act | Missions | Level 3 (Surrounded, three foes) | Level 4 (Surrounded, four) |
| --- | --- | --- | --- |
| 2 | 1 | 170 (140-190) | 220 (180-240) |
| 3 | 2, 3 | 230, 300 (190-360) | 295, 380 (230-480) |
| 4 | 4, 5 | 270, 330 (220-370) | 345, 435 (300-490) |
| 5 | 6, 7 | 355, 465 (300-580) | 480, 640 (400-680) |
| 6 | 8, 9 | 605, 975 (440-1040) | 730, 1295 (560-1400) |

**Ours:** the panel's battle is the act's own (easy, normal or the
challenge by the dark round it, `liberation.c`'s `fight`) set out on
BN5's field by its level (`liberation_field.c`). 490 HP at level 3 in act
5 lies inside BN5's 300 to 580, between mission 6's median and mission
7's, and inside the act's HP a battle (350 to 500, [the run's
structure](../../progression/structure.md)). So it is in line, and stays.

**Why the autopilot lost it:** it turns round on L where every foe
standing is behind it (`src/emu/autopilot.c`, `turn_round`), but turned
it still read each chip's reach as to its right, so its charged shot was
never let go and its chips waited their patience out: the battle could
only time up. `dev` fixed that the same day (the reach the way MegaMan
faces, `facing`). And `--run-depth 14` starts MegaMan at 100 HP with the
starting folder, where an act-5 run's MegaMan has 500 and the act's
chips, so without `god` the act's foes delete him whatever the field.

**Measured with it fixed** (seed 1 at depth 14 on the board as now made,
the autopilot under `--dev dark,god` and `--dev dark,hp=500`, the
scenarios' state read at each turn): the board's first battle is a
guardian's on a level-4 Surrounded field, Shooter and two MegaCorn
(BN5's Undernet), 500 HP. The autopilot took 52 off them in the first
turn and 110 in the second, with the starting folder's Cannons and the
buster; at 500 HP MegaMan lost 90 and 60, and lived to the time up. So
the time up is a `--run-depth` start's folder, not the field: a run at
act 5 brings the act's chips to it.
