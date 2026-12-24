---
type: Design
title: "What a chip is worth"
description: "How useful a chip is to a run beside the others: Capcom's MB for most, a value of the project's own where a run sees it otherwise, which picks go by it, how the folder's codes count, how each chip was tried in a battle and what it changed."
tags: [game, progression, chips, rewards]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T00:50:00Z }
sources:
  - id: owner
    resource: "The owner's calls of 24 December 2026, given in the project's session and written down here"
    title: "A fair value by how useful a chip is beside the others; strength is the wrong measure of which one is better"
    author: human:saschb2b
---

# What a chip is worth

Where the project holds one chip against another for the player, the more
useful one wins. `chip_worth` in `src/core/chip_worth.c` says how useful.

Until 24 December 2026 a won Server took the hardest hitting of four. A chip
that helps had no power there and lost to any Cannon, so two Servers in three
offered three chips that hit, and FullCust, AreaGrab and Invisibl hardly ever
stood in one. A `???` chip kept its record's 1000 and up and always won. The
owner's call: strength is the wrong measure of which chip is better, and each
gets a fair value by how useful it is beside the others.

## The scale

A chip is worth its MB. That is Capcom's own rating, every chip of the three
games has one, and it counts what a power leaves out: how often a chip hits,
how many rows it reaches and how easy it is to land. It also puts the chips
that help beside the ones that hit.

Used once on three viruses that stand still, the 418 attack chips tried that
show a number did what their MB says more often than what their power says:
the rank correlation is 0.03 for the power on the card, 0.24 for MB and 0.44
for the values here, some of which come out of that test.

BN5 and BN4 rate a chip as BN6 does up to 30 MB. Past that they give the last
of a chip's versions more for the same damage: a DrilArm of 70 is 32 MB in BN6
and 51 in BN5. Their standard attack chips count 30 and two fifths of the
rest. Their Navis' chips and the ones that help keep their MB.

## Where a run sees it otherwise

MB was set for the games' own folders, which hold thirty chips picked from
hundreds, and for NetBattles. In a run a chip has to be of use in the folder
MegaMan has today and against viruses. These are worth more or less than
their MB for that, and `own[]` in the same file holds them.

Of use in every folder and nearly every battle:

| Chip | MB | Worth | Why |
| --- | --- | --- | --- |
| Invisibl, Invis | 30, 12 | 48 | Nothing hits MegaMan for six seconds |
| AreaGrab | 8 | 42 | A column more to dodge in, and every sword reaches one further |
| Barr100 | 30 | 38 | Two of a virus's hits, or one of a guardian's |
| Blinder | 9 | 36 | Viruses can't see MegaMan: three Gunners held their fire for ten seconds |
| RedFrut1 | 24 | 34 | Up to 300 HP back, for which Recov300 takes 48 MB. The apple has to be hit first |
| WindRack, StepSwrd | 19, 28 | 34 | 140 and 160 damage over three rows, where M-Cannon's 180 take one |
| Tornado | 16 | 34 | Eight hits of 20, and what adds power adds it to each |
| AirHocky | 19 | 30 | The puck bounces on: six hits of 60 in a full row |
| Fanfare, Discord, Timpani, Silence | 20 | 28 | Trumpy's four songs: four seconds of safety, or enemies that stand still, confused or blind |
| TrplShot | 12 | 24 | HiCannon's 100 damage for half its MB |
| Barrier | 7 | 18 | One hit, whatever its damage |
| PanlGrab | 6 | 16 | One panel of AreaGrab's three |
| Atk+10 | 4 | 14 | Ten more for every hit of the chip before it |

Of less use than their MB says:

| Chip | MB | Worth | Why |
| --- | --- | --- | --- |
| Muramasa | 77 | 45 | As much damage as MegaMan has lost HP: nothing at a full bar |
| Guardian | 64 | 40 | Hits only when an enemy hits the statue |
| Anubis | 86 | 40 | About 90 HP off a group of three in twelve seconds, and the statue takes a hit |
| Atk+30 | 66 | 40 | ColorPt gives the next chip as much for 31 MB |
| NumbrBl | 69 | 35 | The last two digits of MegaMan's HP: 99 at most |
| BlakWeap | 64 | 30 | A full Buster that costs about 10 HP a second |
| ElemTrap | 42 | 26 | Waits for a virus that attacks with an element |
| Geddon3 | 62 | 26 | Swamp under everybody: about 70 HP off each virus in twelve seconds |
| FirePlus | 80 | 26 | Grass for a fire chip, which has to be in the hand too |
| Navi+20 | 36 | 24 | Needs a Navi's chip in the same hand |
| PoisSeed | 37 | 22 | About 25 HP off each virus on it in ten seconds |
| Geddon, Geddon2, Geddon1 | 47, 47, 34 | 16, 16, 12 | Panels gone: viruses move less, and so does MegaMan |
| LavaSeed | 60 | 16 | 20 damage to each virus on it |
| NrthWind | 33 | 14 | For enemies with an aura or a barrier |
| BugFix | 62 | 12 | For a MegaMan with bugs |
| IceSeed, SeaSeed, GrasSeed | 31, 28, 19 | 10, 10, 8 | Ground for one element's chips |

Nothing to hit before the field or the enemy has what they need:

| Chip | MB | Worth | Why |
| --- | --- | --- | --- |
| MchnSwrd, ElemSwrd, AssnSwrd | 37, 43, 50 | 14 | A paralysed enemy, or one on grass, ice or lava |
| Snake, SumnBlk1 to 3 | 34, 30, 40, 46 | 14 | Holes in MegaMan's own area |
| Poltrgst, Ligtnin1 to 3, JunkMan, JunkMnSP | 40, 37, 45, 53, 80, 80 | 14 | Obstacles on the field |
| ColArmy | 25 | 12 | Obstacles on the field, which turn into the soldiers |
| WavePit, RedWave, MudWave | 42, 48, 54 | 14 | Water, lava or holes |
| AquaUp1 to 3 | 22, 28, 34 | 12 | A cracked panel under the enemy |
| GreenWd1 to 3 | 35, 40, 45 | 12 | Grass under the enemy |
| AntiFire, AntiWatr, AntiElec, AntiWood | 58, 54, 59, 55 | 14 | A virus that attacks with that one element |
| AntiSwrd | 33 | 12 | An enemy with a sword |
| Slasher | 18 | 10 | An enemy in MegaMan's own area |
| GrabRvng, GrabBnsh | 50, 24 | 12, 8 | Panels the enemy has taken |

Made for another player's MegaMan, not for a virus:

| Chip | MB | Worth | Why |
| --- | --- | --- | --- |
| SloGauge | 42 | 2 | Slows the Custom Gauge, MegaMan's too |
| Uninstll | 60 | 2 | Takes the NaviCust away |
| AntiNavi | 50 | 2 | Takes a Navi chip away |
| AntiRecv | 37 | 2 | Answers a recovery chip |
| SignlRed | 61 | 2 | Stops chips |

**Nothing at all until MegaMan is dark:** BlakWing and the 19 DS chips of
BN5's Navis. BN5 lets them out only while he is
([Souls](../../multirom/souls.md)), which in a run is the rest of a battle he
used one of BN5's DarkChips in. At any other time he uses the chip and nothing
happens. Their records say so (`xchips_for_dark`), and they count 2. Finds
still hold them: 0.7% of a plain find's chips in BN5's areas and 3% of a
prize's. BN4's are kept out of finds, because a find tells no price, and a
BN4 Navi beaten with dark power leaves his instead
([DarkChips](../meta/darkchips.md)). Whether BN5's should go the same way is
not decided.

`chip_attacks` says which chips attack and which help. A chip attacks where
its card shows a number or `???`, or where its record strikes outright. Six
do neither and hit all the same: BugRSwrd, GunSol1 to 3, GunSolEX and
GunDelEX.

## What goes by it

- **A won Server** offers one chip that attacks, one that helps and one of
  either kind ([Risk the player chooses](structure.md#risk-the-player-chooses)),
  each the best of four. Without the split one scale for all three still left
  half the Servers with nothing that helps, because four rolls in five are
  chips that hit.
- **Tab's three boxes** ([Rescue Pack](../friend-duties/rescue-pack.md)): the
  first attacks, the second helps, the third attacks, each the best of three.

The rest goes by something else. The pools' rarity and the prices are
[the economy's](../economy/overview.md). The Net Dealer's answer to a guardian
and the attack in the first layer's gift are chips to hit with, and go by
damage.

## The folder's codes

A chip outside the folder's codes can still be played, but alone. One in its
codes or `*` goes along with others, so at a Server it counts three times
its worth (`FITS` in `src/layer/server_chips.c`). Codes used to come before
everything else, and a Thunder in a fitting code beat an M-Cannon that
wasn't. Over 68,000 Servers of a folder in S, A and B, by how much a fitting
code counts:

| A fitting code | Chips worth less than 14 | Chips outside the codes | Servers with none in the codes | Mean worth |
| --- | --- | --- | --- | --- |
| before everything, as until now | 5.1% | 3.7% | 0% | 37 |
| not at all | 0.2% | 58% | 19% | 51 |
| twice | 0.2% | 24% | 1.4% | 46 |
| **three times** | 0.6% | 12% | 0.2% | 41 |
| four times | 1.5% | 8.3% | 0.1% | 40 |

Three times is where hardly a weak chip is left and nearly every Server
still has one the folder plays. The chips the layer's own Net Dealer doesn't
sell come first, as before.

## How it was tried

In the game, with every chip dealt, picked and used once
(`foes`, `chip` and `god` of [the dev steps](../../devtools/battle-on-demand.md)):

- **Attack chips**, 444 of the 471 a Server can roll, on three
  Gunners SP of 250 HP in MegaMan's row, from his front column and then from
  the middle one. What hit nothing was tried again on a virus in each row and
  after Geddon's holes, which SumnBlk1 to 3 turned out to need. ColArmy's
  need of obstacles is read from its code.
- **Chips that protect**, for twelve seconds of standing still before a
  Gunner SP and two Mettaurs SP, who take 280 HP off him:

  | Chip | HP lost | Worth |
  | --- | --- | --- |
  | None | 280 |  |
  | LifeAur | 0 | 70 |
  | Barr200 | 70 | 52 |
  | Snctuary | 105 | 62 |
  | Invisibl, Invis | 140 | 48 |
  | Barr100 | 140 | 38 |
  | BblWrap | 140 | 58 |
  | Blinder | 210 | 36 |
  | Barrier | 210 | 18 |
  | Anubis | 210 | 40 |
  | Fanfare, Discord, Timpani, Silence | 280, from two seconds later on | 28 |

  About four HP saved are worth one MB, which is Capcom's own rate for
  LifeAur, Barr200 and Recov120. Before three Gunners SP, who take 210 HP
  every two seconds, Blinder held for ten seconds, Invisibl, Invis and
  Silence for six, Fanfare and Discord for four, and everything else for one
  volley.
- **DblPoint and ColorPt** give the Cannon after them 60 and 30 more. Their
  cards say 20 and 10.

Standing viruses don't measure a chip that is hard to land, and no chip was
tried by a player. The values are meant to be argued with.

## What it changed

Over the same Servers:

| | Until 24 December 2026 | Now |
| --- | --- | --- |
| Servers with nothing that helps | 62% | 0% |
| Chips offered that help | 14% | 40% |
| Servers with a chip that does nothing until MegaMan is dark | 6.7% | 0% |
| Servers with a `???` chip | 8.9% | 1.7% |
| Chips worth less than 14 | 14% | 0.6% |
| Servers with one of [the economy's good chips](../economy/overview.md) | 99% | 99% |
| Mean worth of a chip | 32 | 41 |

The best of four doesn't make every Server the same. The chip that stands
there most, FstGauge, is in one of nine. No attack is in more than one of
twenty, where M-Cannon and TankCan3 were each in one of fourteen before.

The scenarios `server-offer/first-act` and `server-offer/fourth-act` win a
Server each and read what it offers, and `tests/test_chip_worth.c` holds the
scale.

## Changing a value

Change its row in `own[]` and the row above. A changed value changes what
the Servers of a seed offer, so it needs a file in `src/net/layer_make.d/`
([Layer generation](../../code/layer.md)).
