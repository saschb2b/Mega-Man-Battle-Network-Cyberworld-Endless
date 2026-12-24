---
type: Tool
title: "Dev menu: shorter test runs"
description: "Select+R opens the dev menu in battle or on the net (can't die, one-hit enemies, speed, next layer), and `--dev` sets those switches and many with no menu entry (`fragile`, `dark`, `souls=MASK`, `folder=ID`, `hp=N`)."
tags: [devtools]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T21:04:00Z }
---

# Dev menu: shorter test runs

Hold **Select** and press **R**, in battle or on the net, in a development
build (below). The game holds still while the menu is open; **B** or Select+R
closes it.

| Item | Effect |
| --- | --- |
| Can't die | MegaMan's HP stays full, in battle and out |
| One-hit enemies | enemies keep 1 HP: any hit deletes them |
| Random battles | off: no random battles (guardians and challenges still fight) |
| Speed | 1x, 2x, 4x or 8x the game's speed |
| Win this battle | every enemy's HP to 0; they are deleted once the turn runs |
| Heal | MegaMan's HP full |
| +10000 zenny | through the game's own give-zenny script |
| Next layer | the next layer down, at once |
| Next guardian | the layers down to the next guardian, arriving before its room |
| Area | the area of the next layers (Next layer to go there); "the run's" to return to the run's own |

## Development builds alone

The menu is in a developer's own builds and in nothing that is published:
the release's files, the browser build on GitHub Pages, itch.io's, the
PortMaster port and the updates the game installs itself are built without
it, and Select+R opens nothing there. The build says which in `version.h`'s
`CW_DEV_MENU` (read in `src/dev/devtools_built.c`), from the Makefile's `DEV_MENU` (0 unless given: a `make` by
hand, Flatpak's manifest), which `build.py` passes as 1 to the builds made
on a developer's machine (`host`, `linux`, `shot`, `scenarios`, the
consoles' and phones' targets for a device test) and as 0 on GitHub's
runners (`GITHUB_ACTIONS`: CI, its artifacts and the release workflow) and
to `build.py release`, `package` and `flatpak`, wherever they run;
`CYBERWORLD_DEV_MENU=0` or `1` says it outright. Android's build takes it
as Gradle's `cwDevMenu`. The `--dev` switches below are the command line's
and stay in every build: a device test of a release (`--dev statscheck`,
`--dev rollbench`) uses them.

### Lan's friends

[Mayl's walk](../game/by-the-ducks.md), [the NetCafe](../game/netcafe.md)
and [the friends' jobs](../game/last-one-back.md) are in every run but the
week's net. `friends=N` starts further into them, so nobody has to play up
to the part they want to see. Their two pages of the
[Navi Log](../game/meta/achievements.md#lans-friends) fill with them.

For a quick visit, run from the project root.

```sh
python3 tools/cw.py play friends --start 'room --dev friends=1'
python3 tools/cw.py play friends --do stop
python3 tools/cw.py shot 'hp --dev friends=3' --do 'wait 60; place 144 48 1; wait 10; hold UP+RIGHT 64; hold DOWN+RIGHT 32; hold UP+RIGHT 52; wait 200'
```

`friends=1` starts with Mayl's invitation, `2` opens Roll's café,
`3` includes both outings and `4` starts after Lan answered Dex
in class. To try the [rescue drill](../game/last-one-back.md#take-a-side),
start `--scene emu --seed 2 --run-depth 1 --dev quiet,friends=4`.
Walk up to GutsMan or use the step `by patrol`. The shortcut keeps an
existing win or reunion.

`friends=6` skips to [the cornered Navis](../game/last-one-back.md#this-isnt-practice)
with the drill and the reunion behind them. Start on 7 or 16, e.g.
`--scene emu --seed 4 --run-depth 7 --dev quiet,friends=6`
with BN4's ROM beside BN6's. Start again on the same saves for
the next Navi and the pick of two.

Use `friends=5` for [the other four assignments](../game/last-one-back.md#when-to-look-for-them).
On fresh saves, seed 2 with all three games brings Roll to 1
and Glide to 4. Try `by patrol` and speak to either one. Keep the
same saves for their returns on 10 and 13. Seed 3 puts
Mick’s and Tab’s Navis first. Try `hp --dev friends=5` with the
same saves to catch up at their tables.

`friends=7` to `11` put both meetings behind you and leave one friend on
duty for [their own job](../game/friend-duties/four-jobs.md): `7` Roll and
`9` Mick’s Navi on 1 and 10, `8` Glide and `10` Tab’s Navi on 4 and 13. `11` is `10`
with an idea from Tab’s Navi at every SELECT, so a scenario can pack a box it hasn’t seen.
`lost=1` to `12` says who is [lost tonight](../game/friend-duties/four-jobs.md#the-navi-who-is-lost-tonight),
in the order of `patrol_lines.c`. E.g.
`--scene emu --seed 2 --run-depth 1 --dev quiet,friends=7`.

Leave the switch out to play from the first guardian meeting.
What the friends remember is `friends.sav` beside the profile, one of
[the files that travel](../engine/saves.md#what-travels). It's read with
the profile, as the game starts, and written through the usual
checksummed save queue. An older, shorter file reads on with nobody
rescued yet. It adds nothing to Profile or Run. GutsMan's chip lies in
the run's Pack like any other. A café or washroom save whose friends'
file is lost or damaged goes on in the HP.

Until 23 December 2026 all of this was behind `CYBERWORLD_FRIENDS=1` in
development builds. The file was called `friends-preview.sav` then, and it
is still read where there's no `friends.sav`.

### The story's scenes

The scenes at [the base camp](../game/base-camp.md) play in runs begun
from the title. A headless start is told none of them, so that no
[scenario](scenarios.md) has to sit through the opening.

| Switch | What it does |
| --- | --- |
| `story=N` | Rehearses scene N as the run begins, and leaves the profile as it was. The numbers are `enum CampScene`'s in `src/core/story.h`: 1 the opening, 6 the short net's end, 10 to 14 the friends', 15 the other MegaMan's first evening, 16 Lan at his window, 17 the man at the spot, 18 what Dad told a helper, 19 the picture book, 20 what comes up, 21 the morning it has stopped, 22 the door, 23 what it drew, 24 the breakfast, 25 the last evening, 26 Lan's nap and 27 [Dream Land](../game/dream-land.md) with the scenes `storytold=` has |
| `story=99` | Tells a headless run the story as the title's gets it |
| `storytold=BITS` | ... with these scenes behind it, a bit each by the same numbers |
| `storynoted=BITS` | ... and these smaller things, a bit each by `enum CampNote`: 1 the gift on layer 1 taken, 2 patched up down there, 4 Lan has thanked his dad, 8 the Archiver has said that he sent nothing, 10 the other MegaMan was found in a battle with a Navi, 20 and 40 [the two calls on a layer](../game/unknown.md#on-the-way-down), 80 Dad has told Lan what he knows of them, 100 whose page it is that growls in the Nest, 200 [the last fight](../game/unknown.md#the-last-fight) won and its words read, 400 lost to it, 800 what it is, told at home, 1000 its name, 2000 and 4000 [what its hand was and what was after him](../game/unknown.md#what-the-hand-was), 8000 the Archiver has had somebody come for his chips, 10000 and 20000 [the other MegaMan's two calls](../game/unknown.md#tomorrows-net) after the breakfast, 40000 Chaud, 80000 Mayl and 200000 Yai have had their word on it all, 100000 MegaMan has said goodbye to it at a pad, 400000 to 4000000 [the thing on a Glitch layer](../game/glitch-layer.md#what-is-said-of-it) met, its "us" asked about, the lab's glass clean once, the other MegaMan's word at its pad and Chaud's call about it, 8000000 [who tells Lan his dreams](../game/dream-land.md#who-tells-him), and 10000000 or 20000000 one act or two that it has come up since it stopped |
| `otherhome=1` or `2` | Puts [the other MegaMan](../game/both-of-them.md) at the lab: 1 MegaMan had sent him HP, 2 he hadn't. Lan's HP then has the two of them at the gate, or his calls once `storytold=` has scene 15 (`8000`) |

The light in a rehearsed scene is the run's: `--run-depth 6` with
`--scene town` is an evening. `--shot-range` films a scene, and
[Sound in a session](play.md#sound-in-a-session) says how its sound is
kept in step with the frames.

```sh
python3 tools/cw.py play camp --start '--scene town --seed 2 --dev story=2' --until 'campplace=lab'
```

### Command line switches

Switches reset when the game restarts. The same switches start on from the
command line:

```bash
python3 build.py shot --scene emu --dev god,onehit,quiet,speed=4
```

More have no menu entry: `settings` (a headless start reads the data folder's `settings.ini`, `keys.ini`, `pad.ini` and `touch.ini`, as a player's start does and a headless one does not, so that a [scenario](scenarios.md)'s restart finds what Options kept; and A's reach is BN6's, a player's default, where a headless start without it plays Wide, the reach its scripted routes were timed on), `lab` (the Battle Lab's keeper stands in Lan's HP and lists every family the engine holds, whatever the profile's battle data: [the Battle Lab](../game/battle-lab.md)), `fragile` (MegaMan keeps 1 HP in battle, so the
first hit ends the run), `sliprun` (SlipRunr's slide, as if on the
NaviCust's board: B slides MegaMan on the net; issue #697's
[scenario](scenarios.md)), `powers` (the five Crosses and BeastOut open from
the first battle on, for a capture of them: 0.3.0's trailer,
`tools/trailers/v0_3_0.py`, plays one),
`gem` (every random battle with a green Mystery Data on the field, to
check it and its reward; BN5's battles too, with BN5's own find),
`groups`
(every plain random battle an encounter group's, a template and a
filling by the layer's seed and the battle's index; `group=N` template N
alone, 1 the wall and its artillery, 2 the panel war, 3 the summoner and
its guard, 4 clashing answers, 5 one element, 6 the pincer, 7 the swarm,
8 held ground, 9 glass cannons, 10 the bulwark, 11 the nets meeting:
[Encounter groups](../game/progression/encounter-groups.md), Step 1,
built), `noarc` (no act has its arc: every random battle the area's own
and the Server's challenge too, as before the encounter groups were
turned on; with the arcs on `CYBERWORLD_EMU_DEBUG` prints each beat once
and the run log marks the signature's foe `+`:
[Encounter groups](../game/progression/encounter-groups.md), Step 3),
`dark`
(every act's second layer from the second a dark layer, a liberation's
board, [Liberation Missions](../game/liberation/overview.md); `CYBERWORLD_EMU_DEBUG` prints the board as
text, and `CYBERWORLD_AUTOPILOT=1` plays it; with `libpar=N` its par is
N, for each tier of its prize; `CYBERWORLD_AUTOPILOT_ROUTE=1` beside it
seeks the sealed region's route first, its key and then the route, and
takes the way it opens at home), `tourney` (a tournament's Mr.Prog on every layer that can hold one, an act's first from the second act, whatever the seed's coin, the setup's switch and the Glitch warp's layer still honoured: [the tournament](../game/tournament.md)), `tourneyyes` (entered unasked once MegaMan stands free on its layer, for a run the autopilot plays, whose A says No), `tourneyrank=N` (its rank, 0 to 3, whatever the run has won), `glitch` (every act's first layer from
the second holds the Glitch layer's way at its exit pad, [the Glitch layer](../game/glitch-layer.md); with
`glitchstage=N` a Glitch layer held at stage N - 1, 1 to 5, its glitches,
flips and battles, with `glitchlook=AREA` its flips' looks from AREA first
(as `--net-biome` names it, `xN` another game's; more joined by `+`), with
`glitchhold` its first look held on its floor and no other glitch over it
([Checking an area's look](../game/glitch-layer.md)), and with `side=4` the run starts on one; the debug
output names the copy's forms, and stdout the stage a Glitch layer's
exit was reached at), `missed` (with `--scene home`, a special route left unfound on the act before's board: the ROUTE screen's faded row, [the ways on](../game/ways-on.md), The teases), `route` (a special route found: with
`--scene home` on the act before's board, from a layer on its own act's,
so the next fork offers its third way, [Special routes](../game/liberation/special-routes.md), Special
routes), `veteran` (a profile that has met seven
guardians, found two Spins and won three of the rival's duels, where it
has none: the PET's mails for `build.py screenshots pet`), `runs=N` (a
profile with at least N runs behind it, and nothing else of them:
[SciLab's mail](../game/keynote.md#its-mail) waits for the first), `discord` (Discord's presence on a developer's start, a headless one
included, so an autopilot run shows on the friend list and a capture of
Options' Game page has its Discord line:
[Discord's presence](../engine/discord.md)), `folders`
(every starting folder open in the profile: the setup's Folder row turns
through all six, [Decisions and phase one](../game/meta/decisions.md);
and both Soul forms, which the FORM row of `forms` then offers where
their ROMs are read, [MegaMan's forms](../game/meta/forms.md)), `heard=BITS`
(the starting folders heard of, `1 << FOLDER_*`: `heard=2` Blade, its
plain milestone on the setup's shelf) and `shelf` (the shelf seen, as after a
first setup, so a layer's whisper may tell how a locked folder opens; both
[The shelf of starting folders](../game/meta/shelf.md)) and `duels=N`
(the rival's wins made N: `duels=2` brings ProtoMan's netbattle, or his
words naming the third act before it, `duels=1` opens the official gates
of level 1; [The rival: Chaud and ProtoMan](../game/rival.md)), and `hp=N` (MegaMan's max HP made N, and his
HP with it whenever the game moves the max: a later act's guardian, which
a headless start meets at 100 HP, fought at a playtester's HP; the base
BN6 counts HPMemory into moves with the max, so BN6's own sum of the base
and the NaviCust's programs, made again at each return to the map, comes
to N too: his HP stays as the battles leave it, and the map's HP box does
not count up from 100 after every battle, shop or PET, as it did until
session 76; `hp=N/H`
holds his HP at H through the run's first 600 frames, a battle begun
hurt), and
`pieces=MASK` (the set pieces in MASK on every layer whose area has them,
where they find room: 1 purple data, 2 a Rush gap, 4 teleports, 8 a Link
Navi obstacle, 16 a security cube, 32 an arrow lane, 64 an invisible
path; `pieces=32` to look at an area's arrow lane and ride it;
[Set pieces](../world/level-design/set-pieces.md)), and `battler=K` (BN6's Virus Battler K,
1-5, on every normal layer but a guardian's, the first too, at a side
path's end; `--talk battler:FRAME` opens his offer, and the debug log
names where he stands: `battler K at X Y`, for `place`), and
`game=K` (the area's game K on every layer that may play one: 1 the
Undernet's lookouts, 2 Green's vegetables, 3 Robot Control's fire,
which stays in its own area, 4 Sky's patrols and its dark, 5 the
EvilSpirits above a Nest; -1 none anywhere,
[an area plays its own game](../game/field-games.md)), and `train=1`
([ChargeMan's train](../game/field-games.md#the-train) at every exit it can
stop at, layers 4, 7, 10, 13 and 16 of a cycle; -1 at none), and
`viruses=MASK` (the profile's BtlrCard held with the families of the
mask's bits, a bit per AI index 1-29, beside Mettaur and Gunner:
`viruses=0x10000` puts ErthDrgn on it, whose V1 with Mettaur wins Battler
1's series; [The Virus Battler](../world/level-design/virus-battler.md); with `--scene
dive` it is the card left at home), and `mapall` (the layer's map whole,
as if every panel were seen: a capture of the map and its way, as
`tools/before_after.py` compares two builds' with it), and `xcontrol`
(the control family installed as the core starts: BN6's own Mettaur
moved into the engine's free space as AI 32, ids 0x200-0x205, for the foes
step below and `tools/xcontrol.py`; [Transplanted families](../multirom/families.md), Transplanted
families; it takes the place of BN5's CanGard, which is installed
wherever BN5's ROM is read), and `nofamilies` (no family moved into the
engine, BN5's ROM read or not: BN6's battles as the player's ROM has
them, which `tools/xfamily.py` compares with CanGard installed),
`bn4families` (the differential's BN4 families counted, `src/dev/xdiff_bn4.c`;
the families themselves, `src/emu/xvirus_bn4.c` from `tools/xrecipe_bn4.py`,
are installed after BN5's wherever BN4 Red Sun's ROM is read, since 5
November 2026:
Billy as AI 64, ids 0x2C0-0x2C5, for the foes step, `0:foes 2C0@52`; Walla
as AI 67, ids 0x2D2-0x2D7; Elmperor as AI 68, ids 0x2D8-0x2DD; CirKill as
AI 69, ids 0x2DE-0x2E3;
[Transplanted families](../multirom/families.md)),
`xnavicontrol` (the control Navi installed instead of BN5's Navis: BN6's
own HeatMan moved as Navi AI 25, ids 0x1C4-0x1C9, for the foes step and
`tools/xcontrol.py --navi`; [Transplanted Navis](../multirom/navis.md)), and
`nonavis` (no Navi moved into the engine, BN5's ROM read or not: no
Souls then either). BN5's Souls and DarkChips have three:
`souls=MASK` (a new run holding BN5's Souls, bit k Team Colonel's Soul
7 + k: 1 Colonel's, 2 ShadowMan's, 4 NumberMan's, 8 TomahawkMan's, 0x10
KnightMan's, 0x20 ToadMan's, then Team ProtoMan's, bit 6 + k their Soul
1 + k: 0x40 ProtoSoul, 0x80 GyroSoul, 0x100 SearchSoul, 0x200 NapalmSoul,
0x400 MagnetSoul, 0x800 MeddySoul; UNITE on BN6's Custom screen in every battle,
the Souls installed wherever BN5's Navis are: [The proxy form](proxy-form.md)),
`darkchips=MASK` (a new run holding DarkChips, bit k BN5's kind k, its id
187 + k: BN6's four 0x2 DrkSword, 0x4 DarkInvs, 0x40 DarkThnd, 0x80
DrkRecov, BN5's own seven 0x1 DarkCirc, 0x10 DrkLance, 0x20 DarkWide,
0x100 DarkMetr, 0x200 DarkDril, 0x400 DarkTorn, 0x800 DrkSonic; the
first layer puts each that plays in BN6's battles in the Pack:
[DarkChips](../game/meta/darkchips.md)) and `worried` (MegaMan held worried by BN5's
mood in BN6's battles once each opens, so BN5's DarkChips come into the
hand's end, for a capture of one offered: with `hp=999/200` the first
screen opens worried too, and one picked frees the hand's end for the
next; `0:chip 214 R 1` puts DarkCirc R in the folder), and `chipai`
(MegaMan put under BN5's chip AI for the player two seconds into each
battle, for 600 frames, as BN5's DarkInvs puts him: its machine,
`src/emu/darkinvs.c`, with no button pressed after the Custom screen's
OK he picks from his folder's chips, walks to where one reaches and uses
it, its end by its time and BN5's as DarkInvs's: [The chips' code](../multirom/chips-code.md), The
chips' code, DarkInvs, moved). The guest
battles' `slowboot=N` and their `gem` went with them. `folder=ID` makes the
run's folder thirty of chip ID in *, or in its first code where its record
has no * (`folder=286`: every hand DrkSword, for a capture of one chip in
BN6's battles; `folder=218`, DarkDril in D: BN6 draws a chip in a code its
record lacks blank, no picture, no code and no effect, its own JustcOne and
FireBrn2 in * too, and the `chip` step says so where it is given one),
`folder=ID/N` its first N
entries alone; `library=N` puts every Nth chip id in the profile's Library
at the start (1: every chip), for its pictures. On a headless run only,
`recordings` shows the full list in the [PET's Jukebox](../game/pet.md#the-jukebox)
for screenshots. It leaves the profile and the den's cabinet alone.
`archive=N` archives the
first N standard kinds in the chip archive at the start (the gift's pack
from 10, [The chip archive](../game/meta/archive.md)); `alias=ID` makes chip ID a copy of Cannon (an id past
BN6's records, the proof of chip ids past 511) and `reward=ID` makes every
battle's reward chip ID in its first code (a chip on the results screen;
past 511 a reward's wide form); `emblems=N` has the [Navi Log's](../game/meta/achievements.md)
Emblems with a permanent number below N earned at the start (64 at most), the last two of them
unread, for pictures of the log; `pack=N` puts a copy of each of the first N chips in the
Pack, in its first code (the folder editor's Pack and its scroll on the
second screen, issue #75); `programs=N` gives a copy of each of the first
N NaviCust programs, in the first of its colours the ROM draws, with the
check BN6 lists them by (the NaviCustomizer on the second screen, issue
#76), and `program=P` one of program P besides (a guardian's draft beside
a program held: `program=41` and `--seed 11 --run-depth 3` offer HP+50
again, "Held 1", [The NaviCust](../game/navicust.md) 10; `program=48`
BN5's SoulT+1 where its ROM is read, 11); `codes=N` has the profile know the compression codes of the first N
programs that have one (SuperArmor, then Custom1), as if entered in a run
before, kept in its file: the run begins with them compressed and Dad's
Compression mail lists them ([The meta layer](../game/meta/overview.md); `codes=2,programs=2` for a
capture of both on the NaviCust screen); `--talk bugfrag:FRAME` gives one BugFrag, as `bugfrags` gives fifty, and `--talk hpmemoryN:FRAME` N HPMemory in one gift (`hpmemory` one; the issue 934 scenario)
(a DarkChip's last). `clock=N` starts the run with the Net's clock at N
notches ([3. Going back, and the Net's clock](../world/home/going-back.md)): the guardians spawn with its HP, a
tenth more a notch. `CYBERWORLD_AUTOPILOT_BACK=N` has the autopilot take
N trips back from Lan's HP, through its older portals, before a way.

The super bosses ([Super bosses](../game/bosses/super-bosses.md)) have three: `side=N`
starts the run on a side layer at `--run-depth`, 1 the Undernet (its
golden gate) or 2 the Secret Area, Bass's once the title's S is held
(`--marks 08`), or 4 the Glitch layer; `bass=N` and `beast=N` make MegaMan's wins over Bass and
over the Cybeast N, their forms and words by that record (`bass=1` Bass
SP, `bass=2,beast=1` Bass BX). `--talk scrtdata:FRAME` gives the three
ScrtData a golden gate wants. With the debug output on, the music's
state every second shows the approach's fade and the silence after the
battle:

```bash
CYBERWORLD_AUTOPILOT=1 CYBERWORLD_EMU_DEBUG=1 python3 build.py shot --scene emu --run-depth 8 --seed 7 --marks 08 \
    --dev god,quiet,hp=800,side=2 --frames 4000 --shot-range 1700:4000:/src/.build/bass/f
CYBERWORLD_AUTOPILOT=1 python3 build.py shot --scene emu --run-depth 19 --seed 7 --dev god,quiet,hp=800 --frames 4000
```
