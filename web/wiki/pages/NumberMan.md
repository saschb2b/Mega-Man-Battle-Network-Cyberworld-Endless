---
title: NumberMan
summary: NumberMan of Battle Network 5 as a guardian in a run: where he stands with that game's ROM beside BN6's, how his version and HP are set by the act, and what his Guardian Data holds, NumberSoul with it.
categories: Guardians, BN5_guardians
sources: docs/game/bosses/bn5-navis.md, docs/multirom/navis.md, docs/game/team-protoman.md, docs/game/meta/souls.md, docs/game/bosses/sequence.md, docs/game/meta/what-megaman-knows.md, src/layer/xguardian.c, src/layer/guardians.c, src/layer/guardian_lines.c, src/core/run.c, src/core/pacing.c
infobox:
  Kind: Guardian
  Game: Battle Network 5
  ROM needed: BN6's, and Battle Network 5: Double Team DS (USA)
  Card: Master of the Odds
  Guards: [[End_Area]], for [[Seaside_Area]]
  Acts: 1 and 2; the deep acts' pool
  HP as fought:
  Act 1: 600 (V1)
  Act 2: 600 (V1)
  Act 5: 1300 (V3)
  Act 6: 1300 (V3)
  Later cycles: 1600 (SP)
  Soul: NumberSoul
  Navi chip: His own (V1, SP)
  Since: {{v|0.9.0}}
---
**NumberMan** is a Navi of Battle Network 5 who guards a run where [[Battle_Network_5|BN5's ROM]] is beside BN6's: a [[Guardians|guardian]] at the end of an act that [[End_Area]] dresses, fought in BN6's battle engine. His title card calls him "Master of the Odds", and beaten he gives NumberSoul.

## Where he guards

BN5's own net records place him: his SP roams End Area 3 once its story is over, and here he guards the area BN5 sets him in. On the guardian layer of an act that [[End_Area]] dresses he stands in half the runs, by a coin of the run's seed. End Area holds [[ToadMan]] too, and the seed picks between them. From act 2 a second coin puts his Team ProtoMan partner, [[SearchMan_(BN5)|SearchMan]], in his place in half of those. Acts 5 and 6 take their guardian from one pool of every game's Navis that fit the band, and he can come from it where he guards no surface act of the run already. Without BN5's ROM, BN6's guardian stands there.

| Act | The act's band | Version | BN5's HP | Fought at |
| --- | --- | --- | --- | --- |
| 1 | 400 to 600 | V1 | 600 | 600 |
| 2 | 600 to 700 | V1 | 600 | 600 |
| 5 | 1100 to 1500 | V3 | 1300 | 1300 |
| 6 | 1200 to 2000 | V3 | 1300 | 1300 |
| Later cycles | Any | SP | 1600 | 1600 |

He is taken as every Navi of another game is: the lowest of V1 to V3 whose HP reaches the act's band, V2 at least from act 4 (from act 2 on the fourth [[Threat|threat]] rung), SP on later cycles. HP above the band's top is capped as he appears, so the version brings the attacks and the cap keeps the fight's length. Each notch of the Net's clock adds a tenth ([[Guardians#How_one_is_picked|how one is picked]]).

## Behavior

- **The battle.** He fights in BN6's battle engine: his BN5 battle code moved over and held against BN5's own battle frame by frame. So every Cross, Soul, Beast Out and DarkChip of the run comes into it, under the area's boss theme. His attacks and their damage are BN5's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them; in battle he carries BN5's own name for the version.
- **On the net.** He stands in his own BN5 overworld sprite and speaks with his own BN5 face, both read from the player's BN5 ROM as he is met. He logs in as BN6's Navis do and strikes his pose under the title card.
- **His words.** BN5's text is never copied: he speaks lines written for this game, chosen by his record with MegaMan. At a first meeting: "Calculating... Your odds are zero! Let's roll the numbers!"
- **The net's rumor.** Before a first battle, a bystander on the act's first layer passes on his name and one line: "he lets the dice decide, and they like him!"

## Strategy

Once MegaMan has battled him, in any run, he holds battle data on him and says it on arriving at his layer; no mail of Dad's covers BN5's guardians.

- His numbered balls roll down every row. Each number is the ball's HP: break the one in MegaMan's row with a shot.
- His dice blow up around where they land: get clear.
- He stays at the back while his balls roll, which is the time to strike.

He has no weak element; the Net Dealer stocks a hard hitter.

## Rewards

Beaten, he leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| His Navi chip | His own, registered in BN6's chip tables: BN5's V1 of him in the first three acts, his SP from the fourth; in the folder's code or `*` |
| NumberSoul | Unites with a Plus chip; in a SOUL BN5 run, for every battle of the rest of the run ([[Souls]]). In another form, the Cross or Soul of the same kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | |

What the Soul does in battle is BN5's, and The Rockman EXE Zone's wiki lists it. A Soul and a Cross are not worn together. A held Soul leans the run: a quarter of the chips in Mystery Data and a Net Dealer's fourth chip are of its kind ([[Souls#A_held_Soul's_kind|a held Soul's kind]]).

## Notes

- On the fourth threat rung act 2 takes his V2, 900 HP, capped at 700.
- Plus chips are few, so a held NumberSoul leans the run's finds towards them ([[Souls#A_held_Soul's_kind|a held Soul's kind]]).
- With his Soul held he joins a [[Liberation_Missions|Liberation Mission]]'s team with NumberCheck, which takes the items of the dark ahead with no battle.

## History

- {{v|0.9.0}}: guards his area; fought in BN5's own engine on a second core, with no Cross.
- {{v|0.12.0}}: moved into BN6's battle engine: the run's Cross comes into his battle.
- {{v|0.15.1}}: joins a Liberation Mission's team.
- {{v|0.16.0}}: his held Soul leans the run's finds towards its kind.
- {{v|0.24.0}}: his Team ProtoMan partner can stand in his place.
