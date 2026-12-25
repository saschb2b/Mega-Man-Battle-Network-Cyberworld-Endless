---
title: JudgeMan
summary: JudgeMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: Voice of Verdict
  Element: None
  Weak to: Nothing
  In the pools of: Sky Area, Lab Comps, Judge Tree Comp
  Acts, first trip: 2, 3, 4 and 5
  HP:
  Act 2: 700 (V1)
  Act 3: 800 (V1)
  Act 4: 1100 (EX)
  Act 5: 1100 (EX)
  Later cycles: 1600 (SP)
  Cross: None
  Navi chip: JudgeMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**JudgeMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "Voice of Verdict". He guards the second act at 700 HP, the third at 800 and the fourth and fifth at EX, 1100; the sixth act's band begins above that, so he is not its guardian.

## Where he guards

JudgeMan is in the pool of [[Sky_Area]], [[Lab_Comps]] and [[Judge_Tree_Comp]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 2 | 600 to 700 | V1 | 700 |
| 3 | 800 to 1000 | V1 | 800 |
| 4 | 1000 to 1300 | EX | 1100 |
| 5 | 1100 to 1500 | EX | 1100 |
| Later cycles, the Secret Area | Any | SP | 1600 |

No version of his fits act 6, so he stays out of it while another Navi fits. Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against JudgeMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** He stands on the arena in Gregar's own overworld sprite of him and speaks with his own face; his sprite has a log-in and a log-out of its own, which play beside BN6's beam. It is the only guardian's sprite BN6 keeps compressed.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "Order! Order! MegaMan, thou art accused!" There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "he passes sentence with a whip!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that he has no weak element, and keeps two of a hard hitter first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- His whip cracks down a lit row, and his books slam across the field: step off the yellow panels.
- He whips from right in front of MegaMan. That is when a sword lands.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | JudgeMan at the version beaten (V1, EX or SP) |
| A Cross or a Soul | None of his own: by the run's form, the one of his kind, else one the run lacks ([[Forms#The_FORM_row]]) |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to JudgeMan SP, and a win there pays his SP chip ([[Unlocks]]). The [[Battle_Lab|Battle Lab]] can copy each version as soon as MegaMan faces it, even on a loss. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- He has no weak element; the Net Dealer stocks a hard hitter.
- He is one of the six Navis a [[Battles|Server]] can hold at SP from act 4.
- His "thou" is BN6's own script's.

## History

- {{v|0.1.0}}: a guardian.
- {{v|0.11.0}}: he stands as himself on his arena; he had stood as a white ball, his compressed sprite never loaded.
- {{v|0.30.0}}: he guards the first Net's act 2 as well, with 700 HP.

## Gallery

![Before and after 0.11.0](shots/compare-judgeman.png)
