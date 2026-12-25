---
title: TenguMan
summary: TenguMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds (TenguCross) and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
image: shots/guardian-tenguman.png
caption: TenguMan on his arena, in his battle sprite
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: Lord of the Gale
  Element: Wind
  Weak to: Sword
  In the pools of: Sky Area, Mr. Weather Comp
  Acts, first trip: 2, 3, 4, 5 and 6
  HP:
  Act 2: 700 (V1)
  Act 3: 800 (V1)
  Act 4: 1200 (EX)
  Act 5: 1200 (EX)
  Act 6: 1200 (EX)
  Later cycles: 1500 (SP)
  Cross: TenguCross
  Navi chip: TenguMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**TenguMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "Lord of the Gale". He guards from the second act on: 700 HP there, 800 in the third and 1200 at EX in the three acts after it.

## Where he guards

TenguMan is in the pool of [[Sky_Area]] and [[Mr._Weather_Comp]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 2 | 600 to 700 | V1 | 700 |
| 3 | 800 to 1000 | V1 | 800 |
| 4 | 1000 to 1300 | EX | 1200 |
| 5 | 1100 to 1500 | EX | 1200 |
| 6 | 1200 to 2000 | EX | 1200 |
| Later cycles, the Secret Area | Any | SP | 1500 |

Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against TenguMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** Gregar's ROM holds him as a foe but has no overworld sprite and no face of him: he is one of Falzar's five. So he stands on the arena in his battle sprite, mirrored to face MegaMan, logs in by BN6's battle warp-in, and speaks with a portrait the game frames from that same battle sprite on a ground of his title card's colour.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "Hmph! A guest on my wind... Show me your skill, grasshopper!" There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "he's as fast as the wind!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that TenguMan can't stand Sword, and keeps two of a chip of that kind first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- He dashes down a lit row, and his whirlwinds tear holes in MegaMan's panels: watch the footing.
- Between dashes he hovers close, in a sword's reach.
- Sword chips hit him twice as hard: a sword of 80 takes 160 of his HP.

Sword chips hit him twice as hard.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | TenguMan at the version beaten (V1, EX or SP) |
| TenguCross | In a CROSS run, for the rest of the run ([[Crosses]]); if the run holds it already, the next of his kind or one it lacks. In a Soul form, the Soul of his kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to TenguMan SP, and a win there pays his SP chip ([[Unlocks]]). The [[Battle_Lab|Battle Lab]] can copy each version as soon as MegaMan faces it, even on a loss. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- His weakness is on BN6's second wheel, and the Net Dealer stocks a sword against him.

## History

- {{v|0.1.0}}: joins Sky Area's guardians.
- {{v|0.7.0}}: the Net Dealers name his weakness, Sword, and stock one.
- {{v|0.9.0}}: he stands in his battle sprite and speaks with a face.
- {{v|0.24.0}}: his Guardian Data gives TenguCross.
- {{v|0.30.0}}: he guards the first Net's act 2 as well, with 700 HP.

## Gallery

![He speaks with a face framed from his battle sprite](shots/falzar-face.png)
![TenguCross, from his Guardian Data](shots/falzar-tengucross.png)
