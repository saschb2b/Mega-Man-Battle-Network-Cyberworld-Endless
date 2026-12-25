---
title: DarkChips
summary: DarkChips in a run: a flame of darkness on each act's middle layer offers one, each battle a dark power runs in costs 20 max HP for the rest of the run, and a BN5 or BN4 Navi beaten with it leaves his DS chip.
categories: Chips
sources: docs/game/meta/darkchips.md, docs/game/meta/bn6-darkchips.md, docs/game/meta/souls.md, docs/multirom/bn4-chips.md, docs/GUIDE.md, src/director/darkchips.c, src/core/xchips_registry.c, src/core/xchips_registry_bn4.c
redirects: DarkChip, Dark_chips, Flame_of_darkness
image: shots/dark-chip.png
caption: DrkSword's dark power in a BN6 battle
infobox:
  Kind: Chips
  Kinds: 12, one chip each
  Offered by: A flame of darkness, on each act's middle layer
  Price: 20 max HP for each battle one is used in
  In the folder: Three at most
  Switch: DarkChips, in the setup's EXTRAS
  Since: {{v|0.9.0}}
---
**DarkChips** are the dark [[Chips|chips]] of Battle Network 5, brought into a [[Run|run]] as power with a price the run carries: every battle a dark power runs in lowers MegaMan's max [[HP]] by 20, one HPMemory's worth, until the run ends. A flame of darkness offers one on the middle [[Layers|layer]] of each [[Acts|act]], and taking it is always a question.

## The twelve kinds

BN6's ROM still holds five of BN5's DarkChips with their battle code, cut from its Pack in the North American version. The other seven are read from [[Battle_Network_5|Battle Network 5]]'s ROM. A run holds one chip of a kind at most.

| DarkChip | From | Offered by |
| --- | --- | --- |
| DrkSword, DarkThnd, DrkRecov, DarkInvs | BN6's own ROM | Either flame, on every system |
| DarkPlus | BN6's ROM, played by BN5's code | BN5's flame alone |
| DarkCirc, DrkLance, DarkWide, DarkMetr, DarkDril, DarkTorn, DrkSonic | BN5's ROM | BN5's flame |

## Obtaining

![BN6's flame of darkness on a layer](shots/dark-flame.png)

A flame of darkness burns on the middle layer of each act and holds one DarkChip the run lacks, set by the run's seed and the act. On an act one of BN5's [[Areas|areas]] dresses it is BN5's own flame, turned purple, and it may hold any of the twelve. On BN4's areas it holds one of [[#Battle_Network_4|BN4's ten]]. Everywhere else it is BN6's flame with one of BN6's four; it never offers DarkPlus, since BN6's own DarkPlus does nothing.

MegaMan names the chip, says when it comes to the hand and what it costs, and asks. The question starts on No. On Yes the chip goes to the Pack and the flame goes out; after a No the flame keeps burning on its layer and can be asked again. The PET's folder EDIT puts the chip in the folder, three DarkChips at most by BN6's own rule, their cards purple.

Nothing of them carries over: a new run starts with none. The **DarkChips** switch in the setup's EXTRAS leaves the flames out of a run ([[Unlocks]]).

## Effects

### The price

![MegaMan after a battle a DarkChip was used in](shots/dark-chip-price.png)

A battle in which a dark power ran costs 20 max HP for the rest of the run, once a battle however many were used, whichever game's chip it was. MegaMan says so as the battle ends. A DarkChip that fell back to its plain chip (below) costs nothing.

### BN6's four

They play by BN6's rule: each use burns one BugFrag for the dark power, and with no BugFrag left the chip plays as its plain chip instead. The chip stays in the folder for the next battle.

| DarkChip | With a BugFrag | With none |
| --- | --- | --- |
| DrkSword | 400 in LifeSword's range | Sword |
| DarkThnd | 200, a Thunder that paralyses | Thunder |
| DrkRecov | 1000 HP back | Recov10 |
| DarkInvs | Untouchable for eight seconds while the game moves and attacks for MegaMan | Invisibl |

Each but DarkInvs also gives the NaviCust's HP bug for the rest of the battle, DrkRecov's the fastest. The Custom screen shows the dark power's number whether or not a BugFrag is left.

Where BN5's ROM is read, DarkInvs plays by BN5's rule instead: it comes while MegaMan worries, and for ten seconds the game drives him, unseen.

### BN5's eight

BN5's seven and DarkPlus play by BN5's rule. One comes into the hand only while MegaMan worries or is dark, and one used makes him dark for the battle: no [[Crosses|Cross]], no [[Beast_Out|Beast Out]], a weak buster. A battle opens as worried as his HP says: at a quarter of his HP or less he worries from the first turn. A DarkChip once in the hand stays there. DarkPlus adds 50 to the next attack chip.

### Chaos Unison

A DarkChip given up to unite with a [[Souls|Soul]] of its kind is a Chaos Unison, BN5's own. That is no DarkChip used, and it costs no max HP.

| Soul | Chaos Unison with |
| --- | --- |
| Colonel's | DrkSonic |
| ShadowMan's | DarkInvs |
| NumberMan's | DarkPlus |
| TomahawkMan's | DrkLance |
| KnightMan's | DarkDril |
| ToadMan's | DarkWide |

Since a DarkChip comes only while MegaMan worries and UNITE stands only while he does not, a Chaos Unison asks for a chip dealt when hurt and kept for a calmer turn.

## Dark victories

Beat a Navi of BN5's or BN4's in a battle in which a dark power ran, and he leaves his DS chip in place of his V1 or SP.

| Beaten with dark power | Where the DS chip is |
| --- | --- |
| A guardian of BN5's or BN4's | In his [[Guardians#Guardian_Data|Guardian Data]] |
| A round's Navi in a [[Tournament]] | In the champion's prize, where that round pays its Navi's chip |
| BN5's Darkloid in a [[Liberation_Missions|Liberation Mission]] | In the board's prize, within par or better |

BN6's Navis and the [[Super_bosses#Legends|legends]] have no DS chip and leave what they always do.

BN5's DS chips and its BlakWing do nothing until a dark power has run in the same battle. Any of the three games' DarkChips will do, and MegaMan says so when he gets one. No Mystery Data, shop or prize holds them.

No Navi leaves BlakWing or DjangoDS, so BN5's flame offers them once the run holds a DarkChip. DjangoDS is one of the three chips that open [[BassCross_and_SolCross|SolCross]].

BN4's DS chips work at any time. Each battle one is used in costs 20 max HP, like any of BN4's dark chips.

## Battle Network 4

[[Battle_Network_4|Battle Network 4]] marks its dark chips by alignment and plays them only for a dark MegaMan. A run has no such karma, so the one rule holds for them too: a battle one is used in costs 20 max HP. Twenty-eight of its chips count as dark here: ten its flame offers, the seventeen DS Navi chips and the Program Advance DarkNeo.

The ten are DrkCanon, DarkBomb, DrkVulcn, DrkSpred, DrkStage, Hole, DrkLine, ElemDark, BugCurse and BlakBarr. No find or shop holds a dark chip of BN4's. Those BN6 has by name (Static, Muramasa and Anubis) are BN6's own chips at no price.

## Strategy

- The price is the same for one dark use as for five in the same battle, so a DarkChip is best kept for the fight that would otherwise end the run, a [[Guardians|guardian]]'s above all.
- BN6's four need BugFrags, which the NaviCust vendor and the BugFrag Trader also take.
- DrkRecov is a full heal at any point of a run, paid with the max HP it then heals less of.

## History

- {{v|0.9.0}}: DarkChips in runs, BN6's own four with BN6's flame on every system.
- {{v|0.12.0}}: all twelve kinds in BN6's battles; DarkInvs and DarkPlus by BN5's rule; Chaos Unison.
- {{v|0.21.0}}: the price counts for Battle Network 4's dark chips; they stay out of a run.
- {{v|0.29.0}}: BN4's flames offer ten of its dark chips, and a BN4 Navi beaten with dark power leaves his DS chip.
- {{v|0.30.0}}: BN5's Navis leave their DS chips, too, when they are beaten with dark power.

## Gallery

![BN5's flame, turned purple, asks](shots/bn5-dark-flame.png)
![A DarkChip on the Custom screen](shots/dark-chip-custom.png)
![DarkInvs by BN5's rule: the game drives MegaMan](shots/bn5-darkinvs.png)
![DarkPlus: the next Cannon hits 50 harder](shots/bn5-darkplus.png)
![A Chaos Unison](shots/bn5-chaos.png)
