---
title: DiveMan
summary: DiveMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: Terror of the Deep
  Element: Aqua
  Weak to: Elec
  In the pools of: Seaside Area, Aquarium HP, Aquarium Comp
  Acts, first trip: 1 and 4
  HP:
  Act 1: 500 (V1)
  Act 4: 1000 (EX)
  Later cycles: 1500 (SP)
  Cross: None
  Navi chip: DiveMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**DiveMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Aqua Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "Terror of the Deep". He guards a first act at 500 HP and can come back in the fourth at EX.

## Where he guards

DiveMan is in the pool of [[Seaside_Area]], [[Aquarium_HP]] and [[Aquarium_Comp]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 1 | 400 to 600 | V1 | 500 |
| 4 | 1000 to 1300 | EX | 1000 |
| Later cycles, the Secret Area | Any | SP | 1500 |

No version of his fits acts 2, 3, 5 and 6, so he stays out of them while another Navi fits. Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against DiveMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** He stands on the arena in Gregar's own overworld sprite of him and speaks with his own face. His sprite has a log-out of its own but no log-in, so he shows with BN6's beam and leaves by his own animation.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "Awooga! Awooga! Intruder! Dive! Dive! Torpedoes ready!" There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "he hunts from under the water!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that DiveMan can't stand Elec, and keeps two of a chip of that kind first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- He moves unseen under the water, and a chip used then finds no target: wait until he surfaces.
- When his wave lights MegaMan's panels, the back column is the safe one. This is one of the two warnings MegaMan still gives on the layer itself, as it cost runs unwarned.
- His torpedoes run down the rows their shadows are in.

Elec chips hit him twice as hard.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | DiveMan at the version beaten (V1, EX or SP) |
| A Cross or a Soul | None of his own: by the run's form, the one of his kind, else one the run lacks ([[Forms#The_FORM_row]]) |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to DiveMan SP, and a win there pays his SP chip ([[Unlocks]]). With the code he also joins the [[Battle_Lab|Battle Lab]]'s list of foes, at the versions beaten. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- He is one of the six Navis a [[Battles|Server]] can hold at SP from act 4.
- His Navi chip is one of the three in the Navi [[Starting_folders|starting folder]]. Deleting him, an Aqua guardian, opens the Storm folder.
- His "Awooga!" is BN6's own script's, in his own boxes there.

## History

- {{v|0.1.0}}: a guardian of the first act.
- {{v|0.2.0}}: his fall opens the Storm folder; his battle data says to hold the chips until he surfaces.
- {{v|0.17.0}}: the battle data moves to Dad's mail; MegaMan still warns of his wave on the layer.
- {{v|0.24.0}}: his chip in the Navi starting folder.
