---
type: Feature
title: "The Cross Navis and the team picked, as built"
description: "BN6's Cross Navis on a dark board with Team ProtoMan's commands traced in BN5's ROM, each fought as MegaMan in that Cross, the team picked on arrival (`liberation_team.c`, `liberation_pick.c`), and the real ProtoMan with his own WideSwrd where ProtoSoul is held; the owner's decisions 9 and 10."
tags: [game, liberation, bn5]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-06T15:21:00Z }
---

# The Cross Navis and the team picked, as built (25 October 2026)

The owner's decisions 9 and 10 (below), each as recommended: BN6's Cross
Navis join the board with Team ProtoMan's commands, BN5's chip kept for
the Souls; the player picks the team on arrival.

**Team ProtoMan's commands, traced** (romlab on the plain ROM, mission 1
with a unit's Navi id poked; `src/emu/bn5_liberation_cmds.h`,
[ROM data](../../../rom/overview.md)'s BN5's Liberation commands). Team Colonel runs one code
for both versions: a Navi's commands are a mask (a u16 a Navi at
0x08050048: bit n is command n and entry n of the board's text), each
command's check, step and after-battle step are tables by its number, and
its panels come from a table of shapes by Navi and facing (0x08050344).
Team ProtoMan's Navis are ids 1-6 (ProtoMan, GyroMan, SearchMan,
NapalmMan, MagnetMan, Meddy) and their five commands are all there:

| Command | Cross Navi | In BN5's ROM |
| --- | --- | --- |
| Napalm | HeatMan | four ahead and both sides of the third (shape 0x08050762), one battle |
| MagnetBarrier | ElecMan | no battle, no target: every teammate's flag 0x40 (0x08054518) takes his harm to 0 till the Darkloids' phase's end |
| WideSwrd | SlashMan | ScrenDiv's own shape and steps: three across, one battle |
| PanelSearch | EraseMan | the line from the faced panel over dark and item panels with no enemy, ten at most, cut to its item and trap panels: one battle frees those alone; with none, no battle and the Order Point spent |
| BombLiberation | ChargeMan | no battle: the plain dark panel under the flier freed (an item's will not do); his walk mask lets him stand on dark, item and BonusPanels |

The Cross Navis take them by element, as the recommendation set them out:
Fire's area for HeatMan, Elec's shield for ElecMan, the sword's sweep for
SlashMan, EraseMan's search, ChargeMan's flying bomb. The pairing is ours;
the commands are BN5's.

**Who comes** (`liberation_team.c`). Every Navi the run holds: BN5's Souls
whose bodies stand in BN6 (as stage 3 has them), then Gregar's Cross Navis,
the Cross brought or those won from an earlier act's guardians, read from
the run's state alone (`powers_cross_held`: a checkpoint rebuilds the
board before the game's state is back). The board keeps them all for the
command rule; its team is as many as BN5's of the stage has places, the
layer's seed choosing the team the board is made for, and the player the
team that comes.

**On the board.** A Cross Navi stands in BN6's own overworld sprite, as
BN6's guardians stand on layers (`guardian_sprite`: HeatMan 0x47, ElecMan
0x49, SlashMan 0x4B, EraseMan 0x50, ChargeMan 0x4F, each a plain sprite
the map loads with no list of its own), speaks with his own mugshot, and
in play walks as BN6's player in that body. His HP is the median of BN5's
six at the stage (`BN5_LIB_NAVI_HP`, the mean of the middle two: 300 at
acts 2 and 3, 350 at act 4, 500 and 700 at 5 and 6), as BN5 never sends
him, kept as numbers (`cross_hp`, below). His lines keep the
habit BN6 gives him ([Voice](../../../voice/rules.md#the-guardians), The guardians), in
`liberation_team_words.c`. The commands work as BN5's: Napalm's and
WideSwrd's shapes, MagnetBarrier as a BonusPanel's shield over the team
till the next phase, PanelSearch's items and traps of its line freed by
one battle (its menu line greyed where its line holds none: our board
shows every item, so its search has nothing to find), and BombLiberation
from the flier's own panel. ChargeMan flies: while he is in play the
board's fence lets him onto its dark, item and trap panels (our walls,
not BN6's walk: he walks as BN6 walks its player), and A over a plain
dark panel opens his window; BN5's lets GyroMan onto BonusPanels too,
ours not (a BonusPanel here is taken from beside it).

**His battle** is MegaMan in that Navi's Cross from the first turn, with
the Navi's HP: at the first Custom screen's OK the Cross is committed as
CROSSSELECT's commit writes it (`BN6_CROSS_RECORD`, 0 for its chaos, its
used bit in `BN6_CROSSES_USED`), so BN6 crosses him as TURN 1 START!
shows and its own rules run after: a hit of his weakness breaks the
Cross, and he finishes as plain MegaMan. For any teammate's battle, a
Soul's too, MegaMan's Crosses are off CROSSSELECT (their flags cleared
and set back after it: `powers_crosses_hide`) and UNITE is not offered,
so he fights in the teammate's form alone. Deleted there, the Cross Navi
leaves the board as a Soul's teammate does.

**The team picked** (`liberation_pick.c`, `liberation_pick_draw.c`, its
words `liberation_pick_text.c`). After the board's opening look (the
camera to the Darkloid and back) and before L's briefing and PLAYER PHASE
01, where the run holds more Navis than the board has places beside
MegaMan, the TEAM screen opens: our own in BN6's PET look ([The PET's screens: Battle Network's rules](../../../engine/ui.md)),
as neither BN6 nor BN5 has a team screen. The held Navis in a list, those
picked in gold in the ChipFolder's EQUIP corners, the places filled on
the band ("1/2"); for the cursor's Navi his mugshot, HP and weakness, the
form his battles take (ColonelSoul, HeatCross), and his command with its
kind (1 BATTLE, NO BATTLE, ALWAYS ON) and its shape on a small grid. A
picks or puts back (with one place, A swaps), GO! or START takes the team
once every place is filled, B does nothing: the team must come. It opens
on the run's last pick where its Navis are held, the cursor on GO! when
that fills the places, so one press takes it again. Where the pick
differs from the board's team, its Navis go to the team's places, their
bodies are written into the board's objects (`lib_team_dress`: the
objects' scripts' sprite numbers, BN5's bodies copied in again) and the
map is entered again for them, and the par is the planner's for the team
picked (`lib_plan_par`: the board's own plays again, from the seed it was
made with). The board's note (`run.lib`, "CLB5") keeps the team, its par
and the run's last pick, so a CONTINUE takes the same board, team and par
back, and the next board opens on the same pick.

**The command rule in the engine** (`liberation_board.c`). Every held
Navi's command gets its spot, not only the team's, so any pick has its
use: two spots of a shape command's whole shape of dark beside a clean
panel to stand on (ScrenDiv, WideSwrd, TomahawkSwing, Napalm), one dark
line of five for LifeMelody, the spot that darkens the fewest clean panels
darkened where too few stand; an item in a dark line for PanelSearch; a
cache of Order Points and a heart in a two by three for NumberCheck.
MagnetBarrier, SneakAttack and BombLiberation find theirs on every board
(a unit's reach, a DarkHole's guardians, dark panels). The prototype's
check that each command earns its Order Point is not run in the engine.
`LAYER_MAKE` 103.

**The design** (the game-design skill). The experience: "I read this dark
area, then choose who it needs." The dialectic stays the run's, *press on
or prepare*, and the pick adds a loadout's: BN5's places are the budget
(loadout as budget, opportunity cost: taking one Navi leaves another),
and the board's spots for every held command keep each pick situational,
never a dominant one. The loop layers: the session's board, fed by the
run's Souls and Crosses, feeding nothing past the run (variety, not
power). The patterns: per-character subsystems over one chassis (each
Navi's one command), give the defender a verb (MagnetBarrier), an honest
telegraph (the board seen whole before the pick, each command's shape
and kind on the screen), and the player's time respected (the screen
only where there is a choice, the last pick ready under one press). The
costs of a Cross Navi: his form's weakness breaks his Cross in battle,
and his HP is the stage's middle, not a specialist's.

**The measures** (`tests/test_core.c`, `test_liberation_team`: 12 layers
an act, teams of Cross Navis with more held than placed, their HP the
median's):

| Act | Team (held) | Boards | Par | Another pick's par | Commands a play |
| --- | --- | --- | --- | --- | --- |
| 2 | MegaMan, HeatMan (+ Colonel, EraseMan) | 10 of 12 | 5 | 6 | 3.5 |
| 3 | MegaMan, ElecMan, ChargeMan (+ SlashMan, NumberMan) | 12 of 12 | 7 | 7 | 4.0 |
| 4 | MegaMan, SlashMan, EraseMan, HeatMan (+ ElecMan, ChargeMan) | 12 of 12 | 7 | 6 | 8.1 |

A pick's par is the same twice from the same board and pick. The teams of
Souls alone stand as stage 3 measured them (act 2's 16 boards, act 3's
15, act 4's 16), their spots now made for every held command.

**Checked:** the unit tests above and `build.py lint`; the autopilot (its
pick the screen's first, its window a Cross Navi's command where it can
be taken, MagnetBarrier where a unit's reach covers him, the flier onto
plain dark panels) through dark boards with a Cross brought, `--dev
dark,god,onehit`: act 2 (`--run-depth 5`) seed 1 with ElecMan,
MagnetBarrier twice, the board won and its exit taken; seed 2 with
ChargeMan, BombLiberation twice, then a GAME OVER where one hit passed
MegaMan's 100 HP (`god` refills HP between frames, never against one
blow); seed 3 with EraseMan, his battle as EraseCross, then MegaMan's own
Surrounded battle frozen after an AreaGrab (Left for later). Act 3
(`--run-depth 8`, `souls=0x3F`): seed 1 with Colonel and SlashMan,
WideSwrd three times, ColonelSoul's and SlashCross's battles; seed 2
with Colonel and NumberMan (the seed's team; no Cross picked); seed 3 a
plain layer (no barrier found even alone, as stage 3's seeds met). By
hand: the pick screen at acts 2 and 3, Colonel swapped for NumberMan and
the map entered again with NumberMan and HeatMan on the board, HeatMan's
battle in HeatCross on his 300 HP.

**Team ProtoMan's own Navis** (23 November 2026, [Team ProtoMan](../../team-protoman.md)'s
unit 10, On a dark board). A held Team ProtoMan Soul brings its own Navi
by BN5's id, which is his Soul's number (`MATE_PROTOMAN` 1 .. `MATE_MEDDY`
6, `liberation_board.h`), after Team Colonel's and before the Cross Navis,
where the Soul stands in BN6's engine (`soulunite_has_bn5`). His command
is his own, BN5's mask's (ProtoMan WideSwrd, GyroMan BombLiberation,
SearchMan PanelSearch, NapalmMan Napalm, MagnetMan MagnetBarrier; Meddy
none yet, below); a Cross Navi of the same element keeps the one he was
lent, so the command rule's spot serves both and the pick chooses between
their battles. His board HP is a Cross Navi's, the median of BN5's six at
the stage, as Team Colonel's ROM's table (`BN5_LIB_NAVI_HP`) holds its own
six alone; his battle is MegaMan in his Soul, committed at the first OK as
Team Colonel's are, its weakness his Soul's element's (NapalmSoul Aqua,
MagnetSoul Wood).

Each stands and speaks as a guardian of ours (`lib_navi_guardian`).
ProtoSoul is the real ProtoMan's ([The rival](../../rival.md), The
netbattle): he stands, walks and speaks in BN6's own sprite and face (list
6 and mugshot 0x3B, the rival's), as the Cross Navis stand in theirs. His
lines, in `liberation_team_words.c`, are BN6's ProtoMan's habit, a stern
swordsman of few words ([Voice](../../../voice/rules.md#protoman)): curt
with his rival, on Chaud's word. Team Colonel's ROM has no overworld
sprite or face of the other five (its lists 6 and 8 at 0x40-0x44 one
placeholder each, [BN5's Liberation Missions](../../../rom/liberation.md),
Team ProtoMan's bodies), so they take their guardians' (navis 59-64): a
HeelNavi's body and no face, as Nebula's LarkMan and GridMan stand on
their arenas. Their lines take a habit from their look, as Team Colonel's
do: GyroMan a pilot, SearchMan a sniper's few words, NapalmMan a blaster,
MagnetMan's poles, Meddy a nurse.

Meddy joins with Liberation and Pass alone. Her TwinLiberation, traced in
BN5's ROM ([BN5's Liberation Missions](../../../rom/liberation.md),
TwinLiberation), takes two Navis: her battle at one end of a line of 2 to
12 dark panels frees nothing and arms the line; another Navi's
TwinLiberation, a command in no Navi's mask, fights the second battle
that frees the whole line. It waits for a line kept on the board across
turns and a CONTINUE, a second command in the other Navis' windows, its
spot in the command rule and the planner's play of it.

`--dev souls=MASK` holds Team ProtoMan's Souls from bit 6 (64 ProtoSoul,
128 GyroSoul, 512 NapalmSoul, 2048 MeddySoul). Checked:
`liberation-team/command/protoman` (ProtoMan in BN6's body, his WideSwrd
won in ProtoSoul), `pick/protoman` (ProtoSoul held and SlashCross brought,
one place: both listed, ProtoMan picked), `command/gyroman` (a HeelNavi's
body, BombLiberation's panel freed with no battle), `command/napalmman`
(Napalm won in NapalmSoul) and `command/meddy` (her window Liberation and
Pass).

**Without BN5's ROM (December 2026, issue #1023).** Decision 9 holds for
every run, and dark layers stand in a run on BN6's ROM alone, so its
Crosses join there too: before, `lib_team_make` gave such a run MegaMan
alone whatever it held, the likely root of a player's "Copy Navis"
report. Nothing on that path reads BN5's ROM, and no Capcom data stands
in it beyond numbers:

- **The bodies and faces** are BN6's own (`guardian_sprite`, the
  guardians' mugshots), read from BN6's ROM as on any layer.
- **The HP** is `cross_hp` in `liberation_team.c`: 300, 300, 300, 350,
  500, 700 for acts 1 to 6, each the median of Team Colonel's six Navis'
  HP at the mission the act's stage stands for (`BN5_LIB_NAVI_HP`, the
  mean of the middle two; missions 1, 1, 3, 5, 7, 9), read once from
  BN5's ROM and written down as numbers, so the engine derives nothing
  from it at play.
- **The commands' shapes and rules** are numbers in
  `liberation_rules.c` (Napalm's four and its sides, WideSwrd's three,
  PanelSearch's line, BombLiberation's flier), as traced above.
- **The Souls** still need BN5's ROM (`lib_team_held`): their Navis'
  bodies are BN5's.

The team's places stay BN5's (decision 10): two at act 2, three at 3,
four at 4. A run on BN6's ROM alone holds the Cross brought and those
won, so the pick on arrival comes only where it holds more than the
places. Checked: the scenario `liberation-board/cross-team` (seed 5,
act 2, BN6's ROM alone, HeatCross brought): HeatMan on the team at 300
HP, his Napalm taken and won as MegaMan in HeatCross, the board's
panels freed and the play back on MegaMan.

**Left for later:** TwinLiberation (traced, above) and Colonel's Save (not traced);
BombLiberation's flier on BonusPanels; the prototype's earn check in the
engine; an AreaGrab in a Surrounded liberation battle froze the battle
under the autopilot (MegaMan's own, with no Cross in it: lib-battle's
field); the second screen's pick; co-op's pick, one player's each.
