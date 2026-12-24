---
title: Roll
summary: Roll of Battle Network 4 as a guardian in a run: where she stands with that game's ROM beside BN6's, how her version and HP are set by the act, and what her Guardian Data holds.
categories: Guardians, BN4_guardians
sources: docs/game/bosses/bn4-navis.md, docs/multirom/bn4-navis.md, docs/game/bosses/sequence.md, docs/game/tournament.md, src/layer/xguardian_bn4.c, src/layer/xguardian.c, src/core/run.c, src/core/pacing.c, src/core/rom.c
image: shots/bn4-roll.png
caption: Roll in battle
infobox:
  Kind: Guardian
  Game: Battle Network 4
  ROM needed: BN6's, and Battle Network 4: Red Sun or Blue Moon
  Card: The Summoning Petal
  Guards: [[Town_Area]], for [[Seaside_Area]]
  Acts: 1 and 2
  HP as fought:
  Act 1: 600 (V1)
  Act 2: 700 (V1)
  Soul: RollSoul, in a SOUL BN4 run
  Navi chip: Her own (V1, SP, DS)
  Since: {{v|0.21.0}}
---
**Roll** is a Navi of Battle Network 4 who guards a run where [[Battle_Network_4|BN4's ROM]] is beside BN6's: a [[Guardians|guardian]] at the end of an act that [[Town_Area]] dresses, fought in BN6's battle engine. Her title card reads "The Summoning Petal". Her Guardian Data gives her own Navi chip, and a power by the run's [[Forms|form]]: RollSoul in SOUL BN4, else the Cross or Soul of her kind.

## Where she guards

BN4's net records place its Navis, and here she guards the area BN4 sets her in. On the guardian layer of an act that [[Town_Area]] dresses (acts 1 and 2) she stands in half the runs, by a coin of the run's seed. The area holds [[FireMan]] too, and a coin picks between them. Without BN4's ROM, or on a New 3DS whose memory leaves it unread, BN6's guardian stands there.

| Act | The act's band | Version | BN4's HP | Fought at |
| --- | --- | --- | --- | --- |
| 1 | 400 to 600 | V1 | 700 | 600 |
| 2 | 600 to 700 | V1 | 700 | 700 |

She is taken as every Navi of another game is: the lowest of V1 to V3 whose HP reaches the act's band, V2 at least from act 4 (from act 2 on the fourth [[Threat|threat]] rung), SP on later cycles. HP above the band's top is capped as she appears, so the version brings the attacks and the cap keeps the fight's length. Each notch of the Net's clock adds a tenth ([[Guardians#How_one_is_picked|how one is picked]]).

## Behavior

- **The battle.** She fights in BN6's battle engine: her BN4 battle code moved over and held against BN4's own battle frame by frame. So every Cross, Soul, Beast Out and DarkChip of the run comes into it, under the area's boss theme. Her attacks and their damage are BN4's, and [The Rockman EXE Zone's wiki](https://www.therockmanexezone.com/wiki/) has them; in battle she carries BN4's own name for the version.
- **On the net.** She stands in her own BN4 overworld sprite and speaks with her own BN4 face, read from the player's BN4 ROM. BN4's sprites hold no log-in animation, so she shows and goes with BN6's beam alone; and BN4 draws its Navis in four diagonals, so she stands in the one nearest MegaMan.
- **Her card and words.** The title card carries BN4's mark for her version (V2, V3, SP). She speaks lines written for this game; a first meeting's is the older Net's Navis' line, BN4 being the same older Net as BN5. The battle keeps BN4's backdrop.

## Strategy

MegaMan has no battle data in words on her yet: on her layer he names her and no more. The yellow panels that light before an attack, the net's own telegraph, are the guide.

She has no weak element; the Net Dealer stocks a hard hitter.

## Rewards

Beaten, she leaves [[Guardians#Guardian_Data|Guardian Data]] in the arena.

| What | Notes |
| --- | --- |
| Five HPMemory | +100 max [[HP]]; four on the ninth threat rung |
| A Navi chip | Hers: Roll, a chip BN6 has too, in the first three acts, RollSP from the fourth, or RollDS after a win with dark power ([[DarkChips#Dark_victories]]); in the folder's code or `*` |
| A power | By the run's form: RollSoul in SOUL BN4, else the Cross or Soul of her kind |
| A full heal | |
| A draft of three [[NaviCust]] programs | |

## Notes

- Her V1 has 700 HP, past the first act's band, so act 1 caps her at 600.
- She keeps a record across runs, as every guardian does.

## History

- {{v|0.20.0}}: moved into BN6's battle engine.
- {{v|0.21.0}}: guards her area.
- {{v|0.22.0}}: she stands turned to MegaMan; from the left she had shown her back.
- {{v|0.29.0}}: leaves her own Navi chip, no longer CircusMan's.
