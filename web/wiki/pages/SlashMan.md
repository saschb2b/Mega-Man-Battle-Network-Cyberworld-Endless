---
title: SlashMan
summary: SlashMan as a guardian in a run: the areas and acts he guards, his version and HP by act, what his Guardian Data holds (SlashCross) and what MegaMan's battle data says of him.
categories: Guardians, BN6_guardians
sources: docs/game/bosses/guardians.md, docs/game/bosses/sequence.md, docs/game/bosses/overview.md, docs/game/progression/bn6-data.md, docs/game/meta/what-megaman-knows.md, docs/GUIDE.md, src/core/run.c, src/core/pacing.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/layer/layer_words.c, src/core/meta.c
infobox:
  Kind: Guardian
  Game: Battle Network 6
  ROM needed: BN6's alone (Cybeast Gregar)
  Card: The Swift Claw
  Element: Sword
  Weak to: Breaker
  In the pools of: Graveyard, Undernet, The Nest, Judge Tree Comp, Green HP
  Acts, first trip: 2, 3, 4, 5 and 6
  HP:
  Act 2: 700 (V1)
  Act 3: 800 (V1)
  Act 4: 1200 (EX)
  Act 5: 1200 (EX)
  Act 6: 1200 (EX)
  Later cycles: 1500 (SP)
  Cross: SlashCross
  Navi chip: SlashMan (V1, EX, SP)
  Since: {{v|0.1.0}}
---
**SlashMan** is one of BN6's seventeen [[Guardians|guardians]]: a copy of the Navi, set by the Endless Net in the arena at the end of an [[Acts|act]]. His title card calls him "The Swift Claw". He guards from the second act on: 700 HP there, 800 in the third and 1200 at EX in the three acts after it. The short net's Nest, which fights as a fourth act, has him in its own pool.

## Where he guards

SlashMan is in the pool of [[Graveyard]], [[Undernet]], [[Nest]], [[Judge_Tree_Comp]] and [[Green_HP]]. An act takes a Navi whose HP, at the version the act fights, lies in the act's band. From the second act on the areas whose pool holds him are twice as likely to bring him as another Navi, and any area can bring him where the band asks ([[Guardians#How_one_is_picked|how one is picked]]).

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

The battle is BN6's own boss battle against SlashMan, unchanged: his attacks, their damage and his HP by version are BN6's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them. What a run adds is around the fight.

- **On the net.** He stands on the arena in Gregar's own overworld sprite of him and speaks with his own face. He logs in as BN6's Navis do on the net, BN6's beam rising beside his sprite's own log-in, and strikes his signature pose under the title card.
- **His words.** He speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "Slaaash! Fresh prey! My claws will cut you to ribbons!" There is a line for a rematch, for revenge, for a stronger version of him, and a last word when he falls.
- **The net's rumor.** Before a first battle with him, a bystander on the act's first layer passes on his name and one line: "you never see him coming. Just his claws!" It tells his manner, never his moves.
- **The Net Dealer.** From the act's second layer the dealer says that SlashMan can't stand Breaker, and keeps two of a chip of that kind first on his list.

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him, which comes as Dad's mail in the [[PET]]. It says this much; the yellow panels that light before an attack are BN6's own telegraph.

- He leaps beside MegaMan and slashes the lit panel: step off it as he lands.
- Then he spins across the whole field.
- Blades left on MegaMan's side fly back down their rows.
- After his slash he stays close for a moment, in a sword's reach.

Breaker chips hit him twice as hard.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | SlashMan at the version beaten (V1, EX or SP) |
| SlashCross | In a CROSS run, for the rest of the run ([[Crosses]]); if the run holds it already, the next of his kind or one it lacks. In a Soul form, the Soul of his kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | As the second or fourth act's guardian he also grows the board |

What lasts beyond the run is his record. Deleting him twice as a guardian, in any runs, earns his NaviCode: from the third act on every gate sealed with it opens to SlashMan SP, and a win there pays his SP chip ([[Unlocks]]). The [[Battle_Lab|Battle Lab]] can copy each version as soon as MegaMan faces it, even on a loss. A first guardian's fall, his or any other's, opens the Blade [[Starting_folders|starting folder]].

## Notes

- His weakness is on BN6's second wheel: Breaker chips hit him twice as hard, and the Net Dealer's pick is one.
- With SlashCross held he joins a [[Liberation_Missions|Liberation Mission]]'s team with the command WideSwrd.
- Once he has fallen as a guardian in any run, a run can start in SlashCross ([[Crosses#Starting_in_a_Cross]]).

## History

- {{v|0.1.0}}: a guardian.
- {{v|0.3.0}}: the Cross start: a run can begin in SlashCross once he has fallen.
- {{v|0.7.0}}: the Net Dealers name his weakness, Breaker, where they had said he had none.
- {{v|0.16.0}}: he joins a Liberation Mission's team with WideSwrd.
- {{v|0.30.0}}: he guards the first Net's act 2 as well, with 700 HP.
