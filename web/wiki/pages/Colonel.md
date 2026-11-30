---
title: Colonel
summary: Colonel as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
hatnote: For Battle Network 5's Colonel, who gives ColonelSoul, see [[Colonel_(BN5)]].
image: shots/guardian-memory.png
caption: Colonel at a rematch: he remembers
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: The Iron Strategist
  Element: None
  Weak to: Nothing
  In the pools of: RoboDog Comp, Lab Comps, CopyBot's Comp
  Acts, first trip: 4, 5 and 6
  HP:
  Act 4: 1200 (V1)
  Act 5: 1200 (V1)
  Act 6: 1600 (EX)
  Later cycles: 2000 (SP)
  Cross: None
  Navi chip: Colonel (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**Colonel** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "The Iron Strategist". With 1200 HP at V1 he guards no act before the fourth; the fourth and fifth fight his V1, the sixth his EX at 1600.

## Where he guards

Colonel is in the pool of [[RoboDog_Comp]], [[Lab_Comps]] and [[CopyBot's_Comp]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 4 | 1000 to 1300 | V1 | 1200 |
| 5 | 1100 to 1500 | V1 | 1200 |
| 6 | 1200 to 2000 | EX | 1600 |
| Later cycles, the Secret Area | Any | SP | 2000 |

Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against Colonel, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** He stands on the arena in Gregar's own overworld sprite of him and speaks with his own face. He logs in as BN6's Navis do on the net, BN6's beam rising beside his sprite's own log-in.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "Halt, MegaMan. Your advance ends here." There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "his army is huge. One stroke ends it!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that he has no weak element, and keeps two of a hard hitter first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- He sends soldiers: clear them out.
- When a zigzag of panels lights, he warps in to slash. Hits glance off him while he readies it, and he stays beside MegaMan after it.
- In the dark, his cape sweeps the whole row he stands in, with only his own panel lit: leave his row before the dark comes.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | Colonel at the version beaten (V1, EX or SP) |
| A Cross or a Soul | None of his own: by the run's form, the one of his kind, else one the run lacks ([[Forms#The_FORM_row]]) |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to Colonel SP, and a win there pays his SP chip ([[Unlocks]]). With the code he also joins the [[Battle_Lab|Battle Lab]]'s list of foes, at the versions beaten. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- He has no weak element; the Net Dealer stocks a hard hitter.
- He is one of the six Navis a [[Battles|Server]] can hold at SP from act 4.
- Battle Network 5's [[Colonel_(BN5)|Colonel]] is another Navi's copy with a record of his own, and gives ColonelSoul where this one gives no Cross.
- In the game's numbers he is Navi 18; 17 is the place of a Navi the North American version cut, and runs saved before he moved there are changed on loading.

## History

- {{v|0.1.0}}: a guardian.
- {{v|0.2.0}}: his battle data names his slash across a zigzag of lit panels.
