---
title: EraseMan
summary: EraseMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds (EraseCross) and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: The Deleter
  Element: Cursor
  Weak to: Wind
  In the pools of: Graveyard, The Nest, Mr. Weather Comp, Sky HP
  Acts, first trip: 3, 4, 5 and 6
  HP:
  Act 3: 800 (V1)
  Act 4: 1200 (EX)
  Act 5: 1200 (EX)
  Act 6: 1200 (EX)
  Later cycles: 1600 (SP)
  Cross: EraseCross
  Navi chip: EraseMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**EraseMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "The Deleter". He guards from the third act on: 800 HP there, 1200 at EX in the three acts after it. The short net's Nest, which fights as a fourth act, has him in its own pool.

## Where he guards

EraseMan is in the pool of [[Graveyard]], [[Nest]], [[Mr._Weather_Comp]] and [[Sky_HP]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 3 | 800 to 1000 | V1 | 800 |
| 4 | 1000 to 1300 | EX | 1200 |
| 5 | 1100 to 1500 | EX | 1200 |
| 6 | 1200 to 2000 | EX | 1200 |
| Later cycles, the Secret Area | Any | SP | 1600 |

Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against EraseMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** He stands on the arena in Gregar's own overworld sprite of him and speaks with his own face. He logs in as BN6's Navis do on the net, BN6's beam rising beside his sprite's own log-in, and strikes his signature pose under the title card.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "Hyahaha! There you are! My scythe wants to delete you!" There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "he deletes Navis outright. Don't face him weak!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that EraseMan can't stand Wind, and keeps two of a chip of that kind first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- His ghosts soak up shots and drift across the rows: dodge up and down.
- At low HP he erases MegaMan in one blow, so heal before the arena. This is one of the two warnings MegaMan still gives on the layer itself, and the net's rumor says it as a danger too.
- He stays at the back while his ghosts drift. Shoot then.

Wind chips hit him twice as hard.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | EraseMan at the version beaten (V1, EX or SP) |
| EraseCross | In a CROSS run, for the rest of the run ([[Crosses]]); if the run holds it already, the next of his kind or one it lacks. In a Soul form, the Soul of his kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to EraseMan SP, and a win there pays his SP chip ([[Unlocks]]). With the code he also joins the [[Battle_Lab|Battle Lab]]'s list of foes, at the versions beaten. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- His weakness is on BN6's second wheel: Wind chips hit him twice as hard.
- With EraseCross held he joins a [[Liberation_Missions|Liberation Mission]]'s team with the command PanelSearch.
- Once he has fallen as a guardian in any run, a run can start in EraseCross ([[Crosses#Starting_in_a_Cross]]).
- Where BN4's [[SearchMan_(BN4)|SearchMan]] guards, his Guardian Data leaves EraseMan's chip.

## History

- {{v|0.1.0}}: a guardian; acts are banded by HP, as his 800 after BlastMan's 400 was a wall.
- {{v|0.3.0}}: the Cross start: a run can begin in EraseCross once he has fallen.
- {{v|0.7.0}}: the Net Dealers name his weakness, Wind.
- {{v|0.16.0}}: he joins a Liberation Mission's team with PanelSearch.
- {{v|0.17.0}}: the battle data moves to Dad's mail; MegaMan still warns of his erasing blow on the layer.
