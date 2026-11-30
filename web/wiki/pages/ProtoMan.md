---
title: ProtoMan
summary: ProtoMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
hatnote: For Chaud's ProtoMan, who races and duels MegaMan through a run, see [[Rival]]; for Battle Network 5's, see [[DarkProto]].
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: Blade of Justice
  Element: None
  Weak to: Nothing
  In the pools of: Undernet, Secret Area, The Nest, CopyBot's Comp
  Acts, first trip: 6
  HP:
  Act 6: 2000 (EX)
  Later cycles: 2000 (SP)
  Cross: None
  Navi chip: ProtoMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**ProtoMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "Blade of Justice". He is the heaviest of the seventeen: 1800 HP at V1, which no act's band reaches, so a first trip meets him only in the sixth act, at EX with 2000. The Secret Area's first guardian is his SP.

## Where he guards

ProtoMan is in the pool of [[Undernet]], [[Secret_Area]], [[Nest]] and [[CopyBot's_Comp]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

| Act | The act's band | Version | HP |
| --- | --- | --- | --- |
| 6 | 1200 to 2000 | EX | 2000 |
| Later cycles, the Secret Area | Any | SP | 2000 |

Each notch of the Net's clock, moved by a trip back to an area already won, adds a tenth to his HP. From the fourth [[Threat|threat]] rung guardians come at EX from act 2.

## Behavior

The battle is BN6's own boss battle against ProtoMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** He stands on the arena in Gregar's own overworld sprite of him and speaks with his own face. He logs in as BN6's Navis do on the net, BN6's beam rising beside his sprite's own log-in.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "...MegaMan. Draw your weapon. Show me." There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "his shield stops everything, and his sword's a blur!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that he has no weak element, and keeps two of a hard hitter first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- His shield stops shots. Lock-on chips and Navi chips get through.
- When panels light he slashes them, in a cross, a diagonal or a row: step off every one.
- If only MegaMan's own panel lights, his WideSword hits that whole column: leave the column, not just the panel.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | ProtoMan at the version beaten (V1, EX or SP) |
| A Cross or a Soul | None of his own: by the run's form, the one of his kind, else one the run lacks ([[Forms#The_FORM_row]]) |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to ProtoMan SP, and a win there pays his SP chip ([[Unlocks]]). With the code he also joins the [[Battle_Lab|Battle Lab]]'s list of foes, at the versions beaten. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- He is a copy, as every guardian is. Chaud's real ProtoMan is the run's [[Rival|rival]]: his races, his NetBattle and his respect are another record.
- The [[Nest]]'s pool names him beside SlashMan and EraseMan, and the [[Secret_Area|Secret Area]]'s first clear is against his SP; in every run after that [[Bass]] waits there.
- He has no weak element; the Net Dealer stocks a hard hitter.

## History

- {{v|0.1.0}}: a guardian of the deepest act.
- {{v|0.11.0}}: the Secret Area's first guardian is his SP; Bass takes the place after it.
