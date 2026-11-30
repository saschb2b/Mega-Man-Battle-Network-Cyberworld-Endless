---
title: GroundMan
summary: GroundMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds (GroundCross) and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: Driller of Depths
  Element: Breaker
  Weak to: Cursor
  In the pools of: Green Area, Green HP
  Acts, first trip: 3, 4, 5 and 6
  HP:
  Act 3: 1000 (V1)
  Act 4: 1000 (V1)
  Act 5: 1500 (EX)
  Act 6: 1500 (EX)
  Later cycles: 2000 (SP)
  Cross: GroundCross
  Navi chip: GroundMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**GroundMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "Driller of Depths". His 1000 HP closes the third act's band and opens the fourth's, so he guards both at V1; in the fifth and sixth he comes at EX, 1500.

## Where he guards

GroundMan is in the pool of [[Green_Area]] and [[Green_HP]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 3 | 800 to 1000 | V1 | 1000 |
| 4 | 1000 to 1300 | V1 | 1000 |
| 5 | 1100 to 1500 | EX | 1500 |
| 6 | 1200 to 2000 | EX | 1500 |
| Later cycles, the Secret Area | Any | SP | 2000 |

Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against GroundMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** Gregar's ROM holds him as a foe but has no overworld sprite and no face of him: he is one of Falzar's five. So he stands on the arena in his battle sprite, mirrored to face MegaMan, logs in by BN6's battle warp-in, and speaks with a portrait the game frames from that same battle sprite on a ground of his title card's colour.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "Whiiiir! Yo, this is my turf! I'll drill ya right under!" There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "he comes up from below!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that GroundMan can't stand Cursor, and keeps two of a chip of that kind first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- He drills up under the lit panel, and his drill missiles run down the rows their shadows are in.
- Panels he drills through crack: keep moving.
- When he bursts up on MegaMan's side, hit him.

Cursor chips hit him twice as hard.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | GroundMan at the version beaten (V1, EX or SP) |
| GroundCross | In a CROSS run, for the rest of the run ([[Crosses]]); if the run holds it already, the next of his kind or one it lacks. In a Soul form, the Soul of his kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to GroundMan SP, and a win there pays his SP chip ([[Unlocks]]). With the code he also joins the [[Battle_Lab|Battle Lab]]'s list of foes, at the versions beaten. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- His weakness is on BN6's second wheel: Cursor chips hit him twice as hard.
- Where BN4's [[GutsMan]] guards and GutsMan's own chip does not play, GroundMan's is the stand-in: a brawler who breaks the field.

## History

- {{v|0.1.0}}: a guardian.
- {{v|0.2.0}}: his battle data, checked against a recording of the fight, says he bursts up under the lit panel.
- {{v|0.7.0}}: the Net Dealers name his weakness, Cursor.
- {{v|0.9.0}}: he stands in his battle sprite and speaks with a face.
- {{v|0.24.0}}: his Guardian Data gives GroundCross.
