---
title: ElementMan
summary: ElementMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: Lord of Elements
  Element: None
  Weak to: Nothing
  In the pools of: Sky Area, Aquarium HP, Mr. Weather Comp, Sky HP
  Acts, first trip: 3, 4, 5 and 6
  HP:
  Act 3: 900 (V1)
  Act 4: 1300 (EX)
  Act 5: 1300 (EX)
  Act 6: 1300 (EX)
  Later cycles: 1700 (SP)
  Cross: None
  Navi chip: ElementMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**ElementMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "Lord of Elements". He guards the third act at 900 HP and every act after it at EX, 1300.

## Where he guards

ElementMan is in the pool of [[Sky_Area]], [[Aquarium_HP]], [[Mr._Weather_Comp]] and [[Sky_HP]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 3 | 800 to 1000 | V1 | 900 |
| 4 | 1000 to 1300 | EX | 1300 |
| 5 | 1100 to 1500 | EX | 1300 |
| 6 | 1200 to 2000 | EX | 1300 |
| Later cycles, the Secret Area | Any | SP | 1700 |

Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against ElementMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** He stands on the arena in Gregar's own overworld sprite of him and speaks with his own face. Gregar draws that sprite only towards the camera (its story never turns him away), so where the arena would face him up into the screen he stands turned down-left or down-right instead. His sprite has neither a log-in nor a log-out: he shows and goes with the beam alone.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "PIKIRARA... PIKIRI! Fire, water, wood... All obey me." There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "he's never the same element twice!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that he keeps changing his element, and keeps two of a hard hitter first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- His element changes as he fights, so no one element answers him for long: hard hits work whatever he is.
- His whirlwinds run down MegaMan's rows.
- In green, logs burst up under MegaMan as grass spreads.
- He calls his whirlwinds from up close, in a sword's reach.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | ElementMan at the version beaten (V1, EX or SP) |
| A Cross or a Soul | None of his own: by the run's form, the one of his kind, else one the run lacks ([[Forms#The_FORM_row]]) |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to ElementMan SP, and a win there pays his SP chip ([[Unlocks]]). With the code he also joins the [[Battle_Lab|Battle Lab]]'s list of foes, at the versions beaten. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- The Net Dealer has a word of his own for him: he keeps changing his element, hit hard.
- He is one of the six Navis a [[Battles|Server]] can hold at SP from act 4.
- His beeps are BN6's own script's.

## History

- {{v|0.1.0}}: a guardian.
- {{v|0.7.0}}: the Net Dealers say that he changes his element as he fights.
- {{v|0.9.0}}: he stands in his own sprite, turned towards the camera, where he had stood in a HeelNavi's body.
