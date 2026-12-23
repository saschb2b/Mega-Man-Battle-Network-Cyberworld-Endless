---
type: Feature
title: "The Virus Battler"
description: "BN6's Virus Battler in a run: his Mr.Prog on a side path, the BtlrCard on the profile, battle mode 6's VIRUS LIST and timed fight, the five Battlers' series, the stake and the pot, by BN6's own code."
tags: [world, level-design]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T19:09:14Z }
---

# The Virus Battler

BN6's own minigame for the rare viruses, a set piece a run holds now and
then: a Battler Mr.Prog at the end of a side path, his series fought by
BN6's own code (the owner's decisions of 25 October 2026). The addresses
are [ROM data](../../rom/overview.md)'s Virus Battler rows, the names
`src/emu/bn6_battler.h`, the claims [Sources](../../research/sources.md)'s, and
`tools/virus_battler.py` reads the series from the ROM and plays one.

**What BN6 does.** The BtlrCard is a flag (0x1D8): with it set, a rare
virus (version 4 or 5) deleted for the first time ends its results with
"You got new Virus Data", a flag per family, 27 families, Mettaur and
Gunner always held. A Battler's battle is a battle mode of its own (6):
in place of the Custom screen the VIRUS LIST shows the held families with
their V1's HP, attack and MB; one or two are picked (50 MB at most), each
placed on MegaMan's panels by a cursor, and after "Fight with this set?"
both sides fight on their own, MegaMan off the field, his HP untouched,
no Game Over. A gauge at the top is the time limit, about 21 seconds:
every enemy deleted wins, the team deleted loses, the gauge full is TIME
UP and a draw. Each of the five Battlers runs 3, 5, 5, 10 or 10 rounds in
a row, each round a fixed pair of V1 viruses; a loss ends the series, a
first win pays a chip or a NaviCust program, a later one zenny or
BugFrags. Each Battler is a Mr.Prog of his own colour (red, blue, orange,
yellow, gold), never the green one.

**Where he stands** (`src/net/net_pieces.c`, `layer_battler`, which asks
`src/core/run_battler.c`'s `run_battler_at` for the act; placed by
`src/net/net_gen.c`'s `place_battler`). On an act's first layer, from the
second act to the last before the Nest: each of those acts holds one by a
coin of the run's seed, and where no coin came up, one of them anyway, so
a run meets one at least: over 300 seeds, 51% of the endless net's five
such acts (2.6 Battlers a run) and 63% of the short net's two (1.25),
which the unit tests hold between 45% and 65% of both together. He takes the end of a side path after
the blue data have taken theirs (a detour of three panels or more, else a
shorter one, else a room), as BN6's Battlers stand off the way. The
Battler is BN6's by how far the act is through its net: the endless
net's second act has the first, its sixth the fifth (Mettaur and BlastMan
last of all); the short net's second act the first, its third the fifth;
a later cycle's acts the fifth. His layer holds no other Mr.Prog's event:
[SciLab's Link Relay](../../game/real-op.md) keeps off it (a player on
0.27.0 met both, two blue Mr.Progs a few panels apart, and took them for
one doubled). Never on a side layer, a trip back, a
guardian's layer or a dark one. He wears his own Mr.Prog, set by BN6's own
NPC command, which gives his sprite its colour, as it does everyone's who
[shares a sprite](../../rom/graphics.md).

**The card** (`src/director/btlr_card.c`). The profile stores the
BtlrCard and one bit per family (`Profile.btlr_card`, `btlr_data`).
The first Battler gives the card, Mettaur and Gunner before asking
for the stake. Declining still leaves both starters on the card.
How long it lasts comes first, YOURS FOR GOOD! on a run of one's own and
ONLY FOR THIS DIVE! on the week's ([Kept across
runs](../../game/virus-partner.md#kept-across-runs)). On a dive the card
is lent (`BTLR_CARD_LENT`): it is good for the Battlers' series and the
Rares deleted there, and opens [no den and no
partner](../../game/virus-partner.md#closed-on-a-weekly-dive). A player
whose own card is at home (`BTLR_CARD_HOME` on the dive's profile) knows
the rules, so the Battler skips them, asks for the card and lends his.
On each layer the game receives the stored flags and the key item.
After each battle the director reads back any new Virus Data registered
by BN6's results screen and saves it to the profile.

The [Virus Den](../../game/virus-partner.md#joining-the-den) uses the same
27 family flags for its residents. Deleting a Rare or Rare 2 adds an
eligible family once. Its partner starts at V1.

From act 3 (Layer 7) in each cycle, `pacing_rare` in `src/core/pacing.c`
rolls 3% plus two percentage points per completed cycle. This is a
chance to try a substitution. In `src/core/loot.c`, an eligible virus
needs the corresponding Rare form and the encounter must still fit
its HP and damage caps. A successful roll can still give an ordinary
battle. The scenarios `extras-battler/card-given` and
`extras-battler/rare-joins-the-card` cover the starter pair and a
third family's registration.

**The visit** (`src/director/director_battler.c`, his words
`src/layer/battler_words.c`). He names his first pair, as BN6's record
for the round holds it, and his stake: that Battler's repeat prize in
BN6, 500, 700, 1500, 2000 or 3000 zenny, taken by BN6's own zenny check
on Yes (the question starts on No). His words said, a later talk on his
layer (after a No, or too little zenny) is one box, his pair, and the
question, as a shop's second visit is (a playtester sat through his
rounds and rule again, session 76). Each round is BN6's own record
forced (`emu_battle_force_record`): its BATTLE n START!, the VIRUS LIST,
the placing, the fight. The pot starts at the stake, and each win adds
it again; after a win he names the next pair and asks TAKE THE POT (and B)
or FIGHT ON, up to his series' end. A loss or a draw leaves the pot his.
The whole series won pays the pot, and in a run's first series won
against him his BN6 first prize (BN6's own flag for it, `0x1EC` + his
number, clear in a fresh run's game): WindRack \*, HP+500, BugFix \*,
FldrPak2 or SuprVulc V. One series a visit: then he says it is over. While
a series is under way the PET's Save waits (a CONTINUE would find the
stake paid and no pot), and nothing of MegaMan's battles is counted for
its rounds (the run log, a request's battle, the viruses deleted), as
their player object is the first virus placed.

**The numbers** (the game-design skill; [The Virus Battler's stake](../../game/economy/virus-battler-stake.md), The Virus
Battler). Push your luck on a telegraph: the pair is shown before each
choice, so the risk is input, not output. With the stake as the unit, a
win doubles it and each one after adds one more; fighting on pays where
the chance of the next win beats (wins + 1) / (wins + 2). A small card
loses more than it wins; a card grown over runs (variety, never power)
turns it into a long series' pot. One series a visit keeps a strong card
from farming him.

**Practice at home** (issue #921, the owner's call of 29 November 2026:
another NPC in Lan's HP for training, with a screen of his own). A player asked on Discord to try a
team before zenny rides on it. Once the profile holds a BtlrCard of the
player's own, a HeelNavi stands on the two-colour court in [Lan's HP](../home/lans-hp.md),
up the second stair or across the bridge from the Battle Lab (`src/map/lanhp.c`,
his course `src/director/spar.c`, his lines `spar_words.c`): BN6's own
BtlrCard seller is a HeelNavi on Class 1-2's blackboard
([Sources](../../research/sources.md)), so he says he used to sell those
and spars now. Talked to, he opens a screen of ours over the held game
(the owner's call: no chat options, a proper screen; BN6 has none for
it): VIRUS BATTLER on its band, one window with the series shown named on
its band (Red Battler, 3 rounds, to Gold's 10) between the Library's page
arrows, which L and R or Left and Right turn, a round a row with its
pair as the ROM names it and its mark this visit (WON, LOST, DRAW), and
under it his NAVIGATOR box, labelled HEELNAVI, his face and his word
(`spar_draw.c`, [The PET's screens](../../engine/ui.md), Ours). A fights
the round under the cursor, BN6's own record in battle mode 6 as the
Battler's are, from any round of any series; B leaves. The round over,
the screen is back with its mark and his word, the cursor on the next
round after a win. As on the reward pick's screen, A fights only once
the screen has been up a second and A let go (a mash through his words
ran on into a round unseen), the cursor faded till then. There is no
stake, no pot and no prize, and nothing of a round stays: each is fought
inside a snapshot of the game, as the Battle Lab's test battles are
([The Battle Lab](../../game/battle-lab.md), `lab_battle_record`), the
profile's card put in the game for its VIRUS LIST and everything put back
as the round ends. His first words are said once a profile
(`HEARD_SPAR`); a later talk is a box and the screen.

Through the game-design skill: the dialectic is the Battler's own,
prepare or press on, and this is the prepare side, a team learned
against a pair before a stake is paid. It feeds the run's loop through
the player's skill alone, and the meta loop's variety (the card's
viruses tried against every pair). The pattern is a training room at
home (Hades' Skelly, the Battle Lab). The smell it brushes is a
dominant strategy: every series's pairs are fixed records, so a player
can rehearse a Battler before meeting him. That is knowledge, which the
Battler already shows before each choice (his telegraph); the stake still
rides on a fight the viruses play on their own.

Not built: BN6's BugFrags as a repeat prize (the zenny alone is staked).
