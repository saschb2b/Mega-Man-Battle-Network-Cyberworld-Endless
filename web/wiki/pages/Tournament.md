---
title: Tournament
summary: The tournament is an act's climax in Battle Network 4's manner: three Navis in a row in the arena instead of one guardian, shown on BN4's own bracket screen, MegaMan's HP carried from round to round.
categories: Events
sources: docs/game/tournament.md, docs/multirom/bn4-tournament.md, docs/multirom/bn4.md, docs/research/sources.md, docs/GUIDE.md, src/core/run_tourney.c, src/layer/bracket.c
redirects: Tournaments, Bracket
image: shots/bn4-bracket.png
caption: BN4's bracket before round 1: MegaMan and seven Navis of BN6, BN5 and BN4
infobox:
  Kind: An act's climax, in the guardian's place
  Comes: Act 3's arena in the short net; one of acts 3 to 5 each cycle of the [[Endless_Net|endless net]]
  How often: Half the short runs, less the act of a [[Glitch_layer|Glitch layer]]: about five in twelve
  Needs: [[Battle_Network_4|Battle Network 4: Red Sun]] (USA); a profile that has reached the [[Nest]]
  Pays: A Navi chip a round; the final's Guardian Data
  A loss: Ends the run, whichever round
  Since: {{v|0.20.0}}
---
The **tournament** is an [[Acts|act]]'s climax in *Battle Network 4*'s manner: the arena holds three Navis in a row instead of one [[Guardians|guardian]], two rounds below the act's guardian and the final at it, shown on BN4's own bracket screen. MegaMan's HP carries from round to round with no heal between, and a round lost ends the [[Run|run]]. It needs the BN4 ROM beside BN6's ([[Battle_Network_4]]).

## When one comes

A profile meets its first tournament once it has reached the Nest in any run; until then act 3 keeps its single guardian. From then on:

- **The short net:** act 3's arena holds one in half the runs, by a coin of the run's seed.
- **The endless net:** one act each cycle, act 3, 4 or 5, each as likely.
- **Never** in act 1 or 2, in act 6, at the Nest, in the Secret Area, or in the act of the run's Glitch layer. With that act left out, a short run holds a tournament about five times in twelve.

The Tournament switch on the [[Unlocks#Extras|EXTRAS page]] of the run's setup leaves it out. Nothing is rolled as the act goes: the bracket is the seed's, fixed before the act begins, and a reset or a CONTINUE changes none of it.

## How it is announced

The act's card lists the three in the guardian's place, "1: X   2: Y" and "Final: Z", with "???" for a Navi MegaMan has never met in any run. In [[Lan's_HP]], beside a way whose act holds one, MegaMan reads three strong signals where he would read one ("Three strong signals,Lan!"). The Net Dealer names the final's weakness and stocks his answer, as for any guardian; the rounds are not named again.

## The rounds

![Round 1's card, then the battle on BN6's Custom screen](clips/bn4-tourney.gif)

MegaMan steps into the arena, the door saves, and BN4's bracket opens with every entrant on it. Then:

1. **Round 1:** a title card ("Round 1" over the Navi's name), no words, his battle at once. Won, his Navi chip, then the bracket with the round settled.
2. **Round 2,** the same way.
3. **The final:** the act's guardian logs in as a guardian does, his card marked "The final". After his battle the bracket shows MegaMan the winner of all three, then the guardian's last word and his Guardian Data.

Each round is BN6's own battle with its own Custom screen, so the folder's Recovery chips, a [[Souls|Soul]], a [[Crosses|Cross]] and [[Beast_Out|BeastOut]] come anew each round. They are the only heal there is.

### HP carried

The full heal before the arena, which every act's third layer gives ([[Healing]]), is the tournament's one. MegaMan begins each round with the [[HP]] the last one's results screen left him, and the PET does not open between rounds: the bracket is fought with the folder walked in with.

### Each round's strength

Each round's Navi is drawn to a band of HP below the act's guardian band:

| Act | Round 1 | Round 2 | Final |
| --- | --- | --- | --- |
| 3 | 400 to 600 HP | 560 to 800 HP | 800 to 1000 HP, the act's guardian |
| 4 | 500 to 780 HP | 700 to 1040 HP | 1000 to 1300 HP |
| 5 | 550 to 900 HP | 770 to 1200 HP | 1100 to 1500 HP |

A Navi of BN6's comes at the version whose HP fits the band, never with his HP cut. BN5's and BN4's Navis come at the lowest version that reaches the round's floor, held to its top, as they are as guardians. In later cycles of the endless net, where every guardian is SP, the rounds are a version under.

### A loss, a quit

A round lost is BN6's GAME OVER and the run's end, as at a guardian ([[Deletion]]). The arena's door is the tournament's only save: a quit or a crash anywhere in it comes back "From the arena's door", round 1 again with the HP and chips MegaMan walked in with.

## The entrants

The final is the act's guardian as any run draws him, so the card, the dealer's answer and the way chosen in Lan's HP work as always. The two rounds come from the run's seed and the act: every Navi whose HP at some version fits the round's band is as likely as any other, wherever he is from.

| From | Navis |
| --- | --- |
| BN6 | Its guardian Navis, all but ProtoMan |
| BN5, where its ROM is read | Its six guardian Navis |
| BN4 | GutsMan, ThunderMan, WindMan, FireMan, SearchMan, AquaMan, WoodMan, JunkMan, Roll, BurnerMan, SparkMan and TopMan |

No Navi stands twice in a bracket, and none the run has met as a guardian. A round's Navi stays free to guard a later act. ProtoMan is never an entrant (he is the [[Rival|rival]]'s), nor Bass, the Cybeast or a Darkloid. Of BN4's twelve, the nine who guard BN4's areas can also be a final; BurnerMan, SparkMan and TopMan are rounds only.

## The bracket screen

![The bracket after round 1: the winners moved up, the beaten greyed out](shots/bn4-bracket-after.png)

The screen is BN4's own, moved into BN6 and run there, not a copy drawn by the engine. It is BN4's bracket of eight: MegaMan, the three he fights and four more Navis of the pool, who lose their matches as the rounds go. Its title is BN4's by the act: The Den Battle Tournament in act 3, The Eagle Tournament in act 4, The Red Sun Tournament in act 5.

BN4's screen has plates for BN4's own Navis and MegaMan alone. The faces of BN6's and BN5's Navis are made for it from the player's ROMs as the game starts; none is in the download.

## What it pays

- **Each round:** its results screen, as a guardian's battle pays it, and the round's Navi chip at the version fought. A round against one of BN4's Navis pays a BN6 Navi's chip of that round's band in its place.
- **The final:** his Guardian Data, whole: his Navi chip, five HPMemory, the full heal, his Cross or Soul where he has one, and the [[NaviCust]]'s draft ([[Rewards]]).
- **Memory:** each round's Navi counts as met, and later cards name him.

There is no cash-out between rounds: that is the [[Virus_Battler]]'s verb.

## Differences from Battle Network 4

BN4 sets a scenario before each round (an opponent's trouble, an errand) and draws its brackets at random; players liked the fights and reset to steer the brackets (the project's [sources](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/blob/main/docs/research/sources.md), Battle Network 4). Here only the fights come, one after another, and the bracket is shown whole before the act. Both of BN4's versions' Navis enter: Red Sun's ROM holds Blue Moon's too.

## History

- {{v|0.20.0}}: the tournament, on BN4's bracket screen, BN4's first Navis among its entrants.
- {{v|0.21.0}}: JunkMan, TopMan, BurnerMan and SparkMan join.

## Gallery

![On the arena's floor after round 1: the round's Navi chip](shots/bn4-round-chip.png)
![Round 1's title card: TopMan, The Whirling Top](shots/bn4-round-topman.png)

## See also

- [[Guardians]], whose place a tournament takes
- [[Glitch_layer]], whose copy also fights as several Navis
