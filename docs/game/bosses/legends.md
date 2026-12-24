---
type: Design
title: "The older Net's legends"
description: "Issue #1057's nine Navis placed as one design: BN4's MetalMan, KendoMan and VideoMan the tournament's, LaserMan the deep's pool, DarkMegaMan act 5's Darkloid, and the strongest four (Nebula Grey, Duo, BN4's Bass, BN5's Bass) the older Net's legends, an optional fight above the band offered at the endless net's deep forks, staged as the super bosses are and paying a GigaChip."
tags: [game, bosses, design, bn4, bn5]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T20:49:18Z }
sources:
  - id: issue
    resource: "https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/1057"
    title: "Every remaining Navi of BN4 and BN5 moved into BN6's engine"
  - id: owner
    resource: "The owner's words to the session placing the nine, 7 December 2026: \"make sure they are also carefully placed in our seed. Some seem very strong and need high attention to balancing (maybe some are uber bosses and need another special introduction/lore/warning)\""
    title: "The owner's brief"
    author: human:saschb2b
  - id: roms
    resource: "BN5 Team Colonel's stats rows (BN5_ENEMY_STATS, AI 19 and 20) and BN4 Red Sun's enemy records 160-230 (BN4_ENEMY_STATS), read 7 December 2026 with a scratch script"
    title: "Their HP by version"
  - id: code
    resource: "src/layer/legend.c, legend_lines.c, src/core/run.h (run_legend_*), src/director/director_home.c, home_fork.c, boss.c, boss_grand.c, src/dev/pacing_legends.c"
    title: "As built"
---

# The older Net's legends (7 December 2026, issue #1057)

Issue #1057 moved the last nine Navis of BN4 and BN5 into BN6's engine,
each by a session of its own with a provisional place in a run. The owner
asked that they be placed as a set, with high attention to balance, and
that the strongest perhaps become uber bosses with an introduction, lore
and a warning of their own. This page is that design, reasoned with the
game-design skill and checked against [the core loop](../core-loop.md);
[the super bosses](super-bosses.md) are its model, [BN5's Navis](bn5-navis.md)
and [BN4's](bn4-navis.md) the guardians it stands beside.

## The nine, by strength

Their HP by version, read from the ROMs (BN5's stats rows, BN4's enemy
records), beside the act bands of [the structure](../progression/structure.md)
(act 5 1100-1500, act 6 1200-2000; the endless Nest's Gregar 2500, Bass
1800 to 3400):

| Navi | Game | V1 | V2 | V3 | SP | In his game (MMKB, not read here: assumed) |
| --- | --- | --- | --- | --- | --- | --- |
| VideoMan | BN4 | 800 | 1100 | 1400 | 1700 | a scenario's Navi |
| MetalMan | BN4 | 800 | 1200 | 1600 | 2000 | a scenario's Navi |
| KendoMan | BN4 | 800 | 1200 | 1600 | 2000 | a scenario's Navi |
| DarkMegaMan | BN5 | 800 | | | | mission 4's Darkloid |
| LaserMan | BN4 | 1000 | 1400 | 1800 | 2200 | the Undernet's |
| BN5's Bass | BN5 | 1500 | 2000 | 3000 | 3500 | the post-game's superboss |
| Duo | BN4 | 2000 | 2500 | 3000 | 3500 | the last foe |
| BN4's Bass | BN4 | 2000 | 3000 (SP) | 4000 (XX) | | the post-game's superboss |
| Nebula Grey | BN5 | 2000 | 2500 | 3000 | 4000 | the last boss |

Two tiers fall out of it. The first five fit the bands at a version as
every moved Navi does, their HP above a band's top held to it as they
spawn. The last four do not: their weakest version already stands at act
6's top, and each was his game's last word, its final boss or the
superboss past its ending. Held to a band, each is a capped number with
his name on it, and met as one roll of a pool (where their sessions first
set them: the deep's pool, three places of it for BN5's Bass) they were
the smell [the super bosses' design](super-bosses.md) named first,
sprinkling: a legend undersold, three Basses in a run's pools beside
BN6's own.

## The design

- **The experience**: dread and the reveal of a legend of the older Net,
  a fight beyond the act that the player chose knowing what waits, one
  that could go the other way. Challenge first, then the fantasy of a
  veteran meeting his old games' last bosses.
- **The dialectic** is the run's, prepare or press on, at the deep acts'
  climax: the act's guardian is the sure fight, his HP held to the band;
  the legend is pressing on, a fight above the band, the run at stake,
  for a GigaChip in place of a Navi chip and a record.
- **The loop layers**: the progression loop (the act's last fight, its
  climax made a choice) and the meta (his record across runs, his form
  by it, the Library's GigaChips). Nothing of it carries power to the
  next run.
- **What it answers in [the core loop](../core-loop.md)**: lack 2, a
  climax that bites (guardians are won 93% of the time, MegaMan at 81% to
  85% HP): the legend is a test that can go the other way, for those who
  choose it; and lack 5, variety a veteran feels, where the one long
  design post by a player asked for "an optional second guardian".
- **The patterns**: an optional superboss behind a choice (BN6's Bass
  behind his gate; Isaac's locked door beside the floor's exit; Hades'
  Chaos gate, its price said at the gate); bonus with drawback (the
  legend's GigaChip against a fight the band no longer holds, the run at
  stake);
  the honest telegraph (the fork's row says the way leads beyond any
  guardian, MegaMan's read says what he feels, before the choice);
  bosses who remember (his form by his record, as Bass's); foreshadowing
  and payoff; the transitions budget (the super bosses' long entrance,
  shorter at a rematch).
- **The smells avoided**: sprinkling (one place each, decided by the run's
  dress, never a pool's roll); power creep (his data's GigaChip and
  HPMemory are the run's; across runs only his record and the Library);
  a lying telegraph (a legend's way says so on its row and in MegaMan's
  words, and his staging is the super bosses' because his fight is
  theirs in weight); a forced spike (the owner's call on the tournament,
  "forcing it as guardian was really a bad idea": nothing here replaces
  the act's guardian unasked); complexity (one row on a screen the player
  already reads, one sentence a legend).

## Where each of the nine is met

| Navi | Where | How often | Version, HP | Why |
| --- | --- | --- | --- | --- |
| MetalMan, KendoMan, VideoMan | The tournament's rounds ([the tournament](../tournament.md)), on their plates | As the tournament's draw of its pool, by band | A round's band | BN4's scenarios' Navis; no sprite of theirs on Red Sun's maps an area could name (VideoMan), or none of their areas names a third guardian (an area names two) |
| LaserMan | The deep's pool where BN4's Undernet dresses act 5 or 6 | Each as likely as the pool's others, by band | V2 1400 | His records' one group is BN4's Undernet; his band lies inside the deep's |
| DarkMegaMan | Act 5's dark layer's Darkloid (BN5's mission 4), a further choice in act 6's | As the act's Darkloid where BN5's ROM is in | At the act's band, as the four | BN5's mission order (BlizzardMan, ShadeMan, CloudMan, DarkMegaMan, CosmoMan); 800 HP, a Darkloid's |
| BN5's Bass | Legend of act 5 where BN5 dresses the Undernet | Offered at that fork; his way or the act's own | V2 2000, V3 3000 once beaten, SP 3500 on later Nets | BN5's net records set his SP in its Undernet |
| BN4's Bass | Legend of act 5 where BN4 dresses the Undernet | The same | Bass 2000, BassSP 3000 once beaten, BassXX 4000 on later Nets | BN4's records set him in its Undernet alone |
| Nebula Grey | Legend of act 6 where BN5 dresses the Graveyard as its Nebula Area | Offered at that fork | V2 2500, V3 3000 once beaten, SP 4000 on later Nets | BN5's last boss in its last area |
| Duo | Legend of act 6 where the Graveyard is not BN5's, BN4's ROM in | The same | V2 2500, V3 3000 once beaten, SP 3500 on later Nets | BN4's last foe at the run's last act (BN4 dresses no Graveyard) |

The counts over seeds 1-500 are `build.py pacing`'s (the older Net's
legends, and issue #1057's nine by act); the provisional places of the
first five are their own pull requests', kept: each lies in its band.

## A legend's way

**Where.** The fork in Lan's HP before the endless net's act 5 (the
Undernet) and act 6 (the Graveyard): the ROUTE panel
([A layer's ways on](../ways-on.md)) holds the act's own way and, where
the area's dress is a legend's game's, a second row: the same area, a
crown its shape, "Stronger than a guardian" under its name in the price's
gold, the guardian's diamond beside it hollow and NEW until they have met.
Not the short net, whose acts end before the deep; not the Secret Area
(BN6's Bass) or the Nest (the Cybeast), which keep their own masters. A
run meets two legends at most, one a fork, and on every Net after the
first the forks offer them again.

**The warning** stays on the row in gold. MegaMan senses
the darkness, the size of what waits or a signal he can't place. He
recognizes the name only after a battle
([What MegaMan knows](../meta/what-megaman-knows.md)).
The cursor starts on the act's own way, as
on every fork (extra risk is a choice that pays).

**Taken**, the act is the same area and layers, and the legend waits in
the guardian's place; the area's own guardian keeps his for the next Net.
The act's first layer's arrival, L's word on its layers, a bystander's
rumor, the second screen's next step and the last stop before the arena
say an old signal waits at the end, unnamed until met
([the voice rules](../../voice/rules.md)). The arena shares the [super bosses' octagon](super-bosses.md)
where it fits. The theme fades on approach. The camera looks along the
barred path and comes back for the older Net's signal. BN6's beam brings
each of the four in and takes him away.

- Both older Basses arrive in the hush and leave with a short, bare
  log-out. Each floats in the cloak from his own battle, [BN4's](../../rom/bn4.md)
  or [BN5's](../../rom/navis.md), its folds moving independently.
- Nebula Grey begins as BN5's flame of darkness. A shadow draws in
  around it, then a deeper one peaks at the beam. He skips the first
  on a rematch. The owner's call on 15 December was to show the giant
  himself. [His six battle animations](../../rom/navis.md) rise from
  the flame at their full size. The pool and the tips of the fire
  reach past the bars. He draws his fists in and the floor shakes
  as he swings. The camera lowers for the chat and looks up again
  as he recoils after his last word. The edges darken as he sinks
  back into the pool. BN6 takes the last flame away in the beam.
- Duo drops into the beam as the white lifts. His chest flares as he
  hits the floor, the hardest impact of the four. [His hands](../../rom/bn4.md)
  keep moving through his words. The white takes him away again.

The grand title gives the meeting's line and then the epithet below
the name, in his game's form. Grey and Duo fill the frame, so the short
lines take turns above them, leaving room below for their hands.
Taking the data opens the same
[way out](sequence.md) as a guardian's.

**His lore**, in his own voice (`src/layer/legend_lines.c`): the legends
are copies too, the older Net's strongest, which the Net kept when it
copied the older Nets; BN6's Bass alone is real. BN5's Bass knows he is a
copy and does not care ("Copy or not... I am Bass."); BN4's Bass is the
older one, proud of it; Nebula Grey speaks as the dark, fed by every
DarkChip on the Net; Duo came from far away to judge this Net.

**His form** by his record in any run, as BN6's Bass's: his first
meeting's above the act's band, the next once MegaMan has beaten him, his
strongest on every Net after the first; his own HP, never held to a band,
the Net's clock adding its tenth a notch as to any guardian.

**His data**, as the super bosses': five HPMemory (four on threat 9), a
full heal, the NaviCust's draft, his record's zenny, and a GigaChip of his
game's where it plays in BN6's battles: Nebula Grey HolyDrem, BN5's Bass
CrossDiv, BN4's Bass BlakBarr, Duo RedSun; BN4's two BugCurse while their
own sit out, and BigHook where none plays. In place of a Navi chip: none
of the four has one in his game that plays here. BN4's rows give BassSP
and BassXX 5000 zenny at the low busting levels and BlakBarr at the high
ones, 7 in part and 8 up. BlakBarr sits out, so they pay the 5000 at
every level (`drops_of` in `src/emu/xnavi_install.c`). His power is every
guardian's ([MegaMan's forms](../meta/forms.md), What a guardian pays):
none of the four has a Soul or a Cross of his own or a kind, so in CROSS,
SOUL BN5 and SOUL BN4 his data pays a power of the form the run lacks,
and in a run of before forms (the mix) none, as Nebula's Navis pay none
there. Lost, the run ends as at any guardian.

**What each of the nine pays, by form** (CROSS, SOUL BN5, SOUL BN4; the
mix the old rule):

| Navi | Where met | CROSS | SOUL BN5 | SOUL BN4 | The mix |
| --- | --- | --- | --- | --- | --- |
| MetalMan | the tournament | the champion's prize chips (no guardian's power: a round is no guardian) | the same | the same | the same |
| KendoMan, VideoMan | the tournament | the champion's prize chips | the same | the same | the same |
| LaserMan | the deep's guardian | a Cross the run lacks, his Navi chip (V1, SP from act 4) | a BN5 Soul it lacks, his chip | a BN4 Soul it lacks (MetlSoul among them once moved), his chip | his chip |
| DarkMegaMan | act 5's Darkloid | the board's prize (a Server's at par): a Darkloid is no guardian | the same | the same | the same |
| The four legends | a deep fork's legend | a Cross the run lacks, his GigaChip | a BN5 Soul it lacks, his GigaChip | a BN4 Soul it lacks, his GigaChip | his GigaChip |

MetalMan's own Soul, MetlSoul, is wired by his own pull request; where
he is a guardian (none of his places is yet) he pays it in SOUL BN4 as
his own. Where a run holds every power of its form, a guardian's data is
his chip alone, a legend's his GigaChip.

## As built

- `src/layer/legend.c`: who they are, `legend_offer.c` which fork offers each
  (`legend_offered`), their forms (`legend_form`, `legend_step`), their
  GigaChips (`legend_chip`). `src/layer/legend_lines.c`: their words.
- The legend taken is kept in `run.boss_order`'s room past the areas
  (`RUN_LEGEND_ACT`, `RUN_LEGEND_NAVI`, `src/core/run.h`): no save grows,
  a save from before reads none. `run_guardian` gives him for his act;
  `super_grand` (`src/core/super_boss.h`) stages him as a super boss
  (`net_gen.c`'s arena, `boss.c`, `boss_grand.c`, `guardian_objs.c`).
- `src/director/director_home.c` offers his way and takes it;
  `home_fork.c` draws its row, `fork_panel_draw.c` its crown.
- `xguardian.c`: his version and HP by his form, uncapped, his GigaChip in
  his data.
- Nebula Grey is no act's guardian any more (`run.c`'s coin "NGEY" gone);
  the deep pools hold none of the four.
- For tests: `--dev legend=N` takes legend N for the act at
  `--run-depth` (`--dev legend=22` Nebula Grey); `build.py pacing` reports
  their forms beside the bands, how often each fork offers each, and
  where the nine are met by act.

## For the owner

The calls made here on the owner's delegation, each one switch to turn:

1. **The four are legends, not guardians**: optional, offered at the deep
   forks of the endless net only. The gentler switch: offered in the
   short net's last act too; the harder: a legend in the act's place
   unasked (the tournament's first design, which the owner called a bad
   idea).
2. **Their HP is their game's**, above the band (2000 to 4000), where a
   guardian's is held to it.
3. **His pay**: every guardian's power by the run's form, and a GigaChip
   in place of a Navi chip; the price of his way is the fight alone.
4. **DarkMegaMan stays a Darkloid**, not a legend: 800 HP, BN5's own
   mission Darkloid.
5. **A fast win over BN4's Bass pays as a slow one does** (23 December
   2026): 5000 zenny, his row's own, over the 200 a missing chip pays
   ([the owner's call 9 on BN4](../../multirom/bn4.md#the-owners-calls)).
   Since that day a boss is ranked by a boss's times ([BN6's
   battles](../../rom/battle.md), The busting level), and a clean win
   within 50 seconds would have paid 200 where a slower one pays 5000.
