---
type: Feature
title: "A seed of your own"
description: "A run's seed typed on the JACK-IN SETUP's SEED row (issue #915), eight hex digits, Random by default: the same net for anyone with the same seed, setup, ROMs and version, for races; every run's seed on its summary to pass on; a typed seed's run opens nothing and keeps no record."
tags: [game, meta, setup]
generated: { by: claude-code/claude-opus-5-5, at: 2026-11-29T18:00:00Z }
sources:
  - id: issue
    resource: "https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/915"
    title: "A seed of your own: a run's seed typed on the setup, for races on the same net"
  - id: owner
    resource: "The owner's answer on Discord's ideas, 26 November 2026, as the issue quotes it"
    title: "An input field in the run's options; left blank, the seed is random as now"
    author: human:saschb2b
  - id: code
    resource: "src/scenes/title_setup.c, src/scenes/scene_title.c, src/core/save.c, src/director/director_end.c, src/scenes/title_summary.c"
---

# A seed of your own (issue #915)

A player's idea on Discord, answered yes by the owner: type a seed, and
the net is made the same way each time, so friends can race the same run
without being in the same game. The [week's net](weekly-net.md) already
gives everyone one seed a week; this is the same for any day and any
group, by hand.

## The SEED row

The [JACK-IN SETUP](decisions.md)'s RUN page ends on **Seed**, after
Threat. It shows **Random**, as every run was made before: a new net each
time. A on the row types one: eight hex digits (0-9, A-F), the run's whole
32-bit seed, one digit under an orange bar. Up and Down turn it, Left and
Right move along, A keeps the seed, B puts the row back as it was. Left
and Right on the row switch between Random and the seed typed last, which
the profile keeps (`profile.last_seed`). The setup always opens on
Random: a typed seed's run counts for nothing (below), so a setup that
remembered it would cost a player who forgot it his unlocks.

There is no screen of BN6's that takes a run's seed, so the row is ours,
drawn in the setup's own PET look ([the PET's screens](../../engine/ui.md)).

## The same net

A typed seed makes the run with `run_new(seed)` alone. A random run goes
through `run_new_varied`, which takes the next seed where the first act's
guardian or area is the profile's last run's: that step reads the profile,
so a typed seed skips it. Two players who type the same seed, set the same
setup (net, folder, form, Cross or Soul, threat, the helpers and the
extras), have the same ROMs read (BN5's and BN4's areas join the net
where their ROM is) and play the same version (`LAYER_MAKE`) walk the
same net: its areas in the same order, the same guardians, the same
layers. The row's information box says so: "Same seed, setup, ROMs and
version: the same net", and under it "Opens nothing. No record".

What it does not promise: a few finds read the profile, as they do in
every run. Mystery Data's chips lean on the Library, a Spin comes in a
colour the profile lacks, the Secret Area is Bass's once a profile has
cleared it ([super bosses](../bosses/super-bosses.md)). The net is the
same; a few of the things in it are each player's own. A race seed from
a standard profile, as the week's net plays, would close that gap and is
left for a later step.

Every run's summary shows its seed on RECORDS' band ("SEED 2F000000"), a
random run's too, so a good run can be passed on and raced. A dive's is
the week's and is not shown.

## A typed seed's run counts for nothing

The design call (the game-design skill): the dialectic is the run's
integrity against the players' race. A known seed can be learned by
heart: it shows where the guardians stand and what the dealers sell, so
a typed seed would be a farm for unlocks. The week's net settled the
same tension the same way, kept apart from the meta layer both ways, and
a seeded run follows it on the player's own profile:

- Its end opens nothing (`meta_run_quiet`): no threat rung, folder, Cross
  or Soul start, form, BeastOut, title mark or colours, and no form's
  best win.
- It keeps no record: the best layer, the totals of Navis and viruses,
  Secret Area and Nest clears stay as they were, and the summary marks no
  new best. It is still a run played (`profile.runs`), which the setup and
  MegaMan's first-run words go by.
- What it collects stays collected, as in any run: the Library's entries,
  the battle data on virus families, programs found.
- The anonymous statistics count it as any run, with `seeded` in its
  setup so it can be told apart ([statistics](../../devtools/statistics.md)).

The summary's information box says it in the closest goal's place: "A
typed seed's net. It opens nothing and sets no record".

The profile keeps the run's seed (`profile.seeded_run`) and that it was
typed (`profile.seeded_on`), set as it begins, so a CONTINUE's run ends
as it began; `profile_run_seeded` reads them. `Run` is unchanged.

The scenario `tests/scenarios/run_seeded.py` plays it: a seed typed, the
run jacked in on it, MegaMan deleted, the summary's seed, nothing opened,
no record, and the next setup on Random with the seed an arrow away.
