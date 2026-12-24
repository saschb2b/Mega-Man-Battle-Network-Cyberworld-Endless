---
type: Feature
title: "DarkChips"
description: "The flame offers twelve BN5 kinds or a subset under BN6 rules, and ten more on BN4 layers. Using dark power costs 20 max HP per battle, and a BN5 or BN4 Navi beaten with it leaves his DS chip."
tags: [game, meta]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T01:50:00Z }
---

# DarkChips (3 October 2026; in every battle since issue #82)

BN5's DarkChips came into runs with BN5's battles (issue #64, the
owner's decisions): power for a run, at a price the run carries. Until
issue #82's last round they played only in BN5's own engine, on the
guest core ([Guest battles](../../multirom/guest-battles.md)); now every battle is BN6's
engine's, and all twelve BN5 kinds play there alongside BN4's dark chips
([One net: the design](../../multirom/one-net.md), call 6 and the last round).

- **The dialectic** is survival now against strength later: a DarkChip
  wins the battle MegaMan might have lost, and every battle one is used
  in leaves him weaker for the rest of the dive.
- **The pattern** is a bonus with a drawback (costed power forces
  commitment, docs/design: principles): the price is the owner's, "a
  hefty price": each battle a dark power ran in lowers MegaMan's max HP
  by 20, one HPMemory, for the rest of the run, whichever net's chip it
  was. BN5's own -1 is nothing at a run's HP.
- **Twelve kinds, one chip each**: BN6 keeps five of BN5's twelve with
  their code ([BN6's own DarkChips](bn6-darkchips.md)); BN5's other seven are the chip
  registry's (ids 214-220: DarkCirc, DrkLance, DarkWide, DarkMetr,
  DarkDril, DarkTorn, DrkSonic). A kind held is one chip in the Pack, and
  goes into the folder by the PET's EDIT, three DarkChips at most (BN6's
  folder rule; their cards purple).
- **Each by its net's rule**: BN6's four by BN6's (a BugFrag a use for
  its dark power, its base chip without one; below); BN5's own seven by
  BN5's: they come into the hand only while MegaMan worries or is dark,
  BN5's mood brought into BN6's battles ([Transplanted Souls](../../multirom/souls.md), Transplanted
  Souls, S7), and one used makes him dark for the battle (BN6's dark too:
  no Cross, no Beast Out, a weak buster). DarkPlus plays by BN5's rule
  where its ROM is read (issue #82's final engine round: 50 more for the
  next attack chip), and BN5's flame offers it there (the owner's call of
  13 October 2026, below).
- **When he worries** (4 October 2026): BN5 worries MegaMan by hits, 10
  off his mood each, and opened every battle calm, so it took seven hits
  in one battle, whatever his HP: a playtester at 10 of 120 HP never saw
  his DarkChip. A battle opens as worried as his HP says: worried from
  the start at a quarter of his HP or less, else as much calmer as he is
  whole, BN5's hits doing the rest. BN5 deals it into the hand's end the
  next time chips are drawn while he worries; a counter hit's Full
  Synchro calms him first, as in BN5.
- **Where a run gets them:** a flame of darkness on the middle layer of
  each act, holding a DarkChip the run lacks (from the run's seed and the
  act): BN5's flame (Nebula Area's, copied from the player's BN5 ROM as
  its HeelNavi is, and turned purple: the owner's "dark purple ghost
  flame") on the acts BN5's areas dress, offering every kind, DarkPlus
  among them where BN5's code plays it, and BlakWing and DjangoDS once the
  run holds a dark power ([Dark victories](#dark-victories)). A BN4 area's
  flame offers one of
  its ten chips. BN6's areas offer their four, never DarkPlus. MegaMan names the chip, what DarkPlus
  does ("My next attack chip hits 50 harder!", its power the record's),
  when it comes and its price before it is taken, all of it the first
  time a profile meets one (a returning playtester heard only "when I'm
  hurt badly", session 68), the words following the rule the chip plays
  by; then asks, starting on No, as BN6's own costly questions do
  ("MegaMan, jack out?", a strength test's "ARE YOU READY?": bn6f's
  `ts_select 0x6, 0x81`), its options about a second after the
  question: on Yes, an A pressed through the words took a DarkChip
  unchosen twice (session 77), and the pause keeps the paging A that
  said No (sessions 67 and 68) from sending a playtester through the
  whole chat again (`ta_ask_costly`). Yes gives the chip to the Pack,
  and the flame goes. A later talk at the flame on its layer, after a
  No, is one box and the question ("Lan... It's still burning.
  DrkSword!"): kai13 heard a first flame's eight boxes again (session
  78). BN6's flames' talk is the same.
- **Counted as each net counts a use:** BN6's where its dark power ran (a
  BugFrag paid); BN5's where it ran by BN5's rule, both where BN6 runs a
  chip's after-effects, once a battle however many ran. A DarkChip given
  up for a Chaos Unison is no DarkChip used (BN5's rule): no max HP for
  it (the owner's call of 4 October 2026).
- **Variety, not power, across runs:** nothing of them carries over, not
  the chips, not their price; a new run starts with none. A run
  continued without BN5's ROM keeps BN5's seven; they sit out of its
  battles until the ROM is back.
- **The owner's calls of 13 October 2026** ("yes to all"; they replace
  the "is the owner's call" lines of issue #82's last rounds):
  1. *DarkInvs:* BN5's own DarkInvs replaces BN6's DarkInvs rule wherever
     BN5's ROM is read: BN5's code in BN6's record 289 (as DarkPlus's
     290), BN5's rule, the game driving MegaMan. BN6's rule (a BugFrag a
     use, Invisibl without one, BN6's flame's words for it) stays only
     where BN5's ROM is absent: a 3DS without it, a run with BN6 alone.
     The price stays as decided: 20 max HP for a battle its dark power ran
     in, once a battle; a DarkChip given up for Chaos Unison costs
     nothing. Built the same day ([The chips' code](../../multirom/chips-code.md),
     DarkInvs, moved): BN5's code moved into BN6's engine, held to BN5's
     battle frame by frame; where BN5's ROM is read DarkInvs comes into
     the hand while MegaMan worries, makes him dark, and for ten seconds
     the game drives him, unseen; its flame's words say so ("For ten
     seconds,the darkness takes over!", then that nothing can touch him)
     with BN5's rule's. Seen in play (`--net-biome x0 --dev worried,god`,
     `chip 289 * 1`): the game fired his buster and threw his MiniBomb, the
     Mettaur fell, max HP 140 to 120 once, the next battle his own.
  2. *DarkPlus:* offered by BN5's flame of darkness, by BN5's rule (50
     more for the next attack chip), never by BN6's flame: BN6's US
     DarkPlus does nothing, and offering it there would be a trap. Built:
     BN5's flame offers it where BN5's code plays BN6's record 290
     (`dark_kinds_offered`), its pick from the run's seed and the act as
     before, DarkPlus where it falls; MegaMan says what it does; the Pack
     lists it with BN5's own art (`src/core/chips.c`, `darkbn6_records`)
     and EDIT puts it in. Seen in play (`tools/play.py`, seed 1024,
     `--net-biome x0 --run-depth 2 --dev worried,god`): the flame's words,
     DarkPlus taken to the Pack and swapped into the folder, dealt by
     BN5's worried rule, the next Cannon "40+50", 100 max HP to 80 after
     the battle, once.
- **The owner's call of 10 November 2026, BN4's dark chips:** BN4 Red
  Sun marks 31 of its chips dark (its record's alignment: Static, Hole,
  DrkLine, Muramasa, Anubis, ElemDark, BlakWing, the DS Navi chips) and
  plays them only for a dark MegaMan, by its karma
  ([BN4's chips in a run](../../multirom/bn4-chips.md), BN4's light and dark chips). A run
  takes no karma, so the owner's answer, asked what such a chip costs:
  "Same 20 max HP". One rule for every dark chip: a battle a dark chip
  of BN4's is used in is a battle a dark power ran in, 20 max HP for the
  rest of the run, once a battle, whichever net's chip it was.
  **BN4 areas, 20 December 2026.** The middle layer’s flame draws
  from DrkCanon, DarkBomb, DrkVulcn, DrkSpred, DrkStage, Hole, DrkLine,
  ElemDark, BugCurse and BlakBarr. It offers an unowned chip and names
  the 20 max HP price. The player gets star code where available, else
  its first valid code. The run’s dark save appends these holdings and
  keeps the layer’s offer. Earlier saves load with that tail empty.
  The BN5 explanation of worried mode stays with its own flame. The
  DS Navi chips come from dark victories. See the [chip routes](../../multirom/bn4-chips.md).

  **Built** (10 November 2026): the registry lists BN4's dark rows
  (`xreg4_dark_ids`, written by `tools/xreg_bn4.py` from BN4's records:
  an alignment of dark, or a DarkChip by its effect flags), 28 of its
  193: Hole, DrkLine, ElemDark, BugCurse, BlakBarr, the DS Navi chips'
  17, the Program Advance DarkNeo and BN4's five DarkChips of names the
  run lacks (DrkCanon, DarkBomb, DrkVulcn, DrkSpred, DrkStage). The
  price's hook on every chip MegaMan runs (`darkbn6.c`, BN6's
  `BN6_DARK_AFTER`) tests them with the twelve kinds
  (`dark_bn4_is`, `DARK_RAN_BN4`), and the battle's end takes the 20 max
  HP as for any dark power, MegaMan's words the same. Nothing else of a
  dark chip's rules is theirs: no kind of the twelve, no BugFrag, no
  mood; one plays from the hand like any chip of its unit, and the price
  is the whole of its darkness. What a dark MegaMan of BN4's has beyond
  the chip (his look, his dark power's other limits, his karma) is not
  taken. Seen in play (`tools/cw.py play`, `--dev alias=601`: DrkVulcn's
  row, a dark one, given Cannon's record so that it plays before its unit
  is moved): one used on a Mettaur, 140 max HP to 120 after the battle
  and MegaMan's line; two used in one battle on two Mettaurs, 140 to 120
  once; a battle won with BN6's own Cannon, 140 still. `tools/xreg_bn4.py`
  lists a dark chip as playing since. The autopilot never picks one, as
  it picks no DarkChip. BN4's dark chips BN6 has by name (Static,
  Muramasa, Anubis) stay BN6's own chips, one chip a name, at
  no price, and BlakWing is BN5's; its light chips, 63, play for any MegaMan at no price. The
  first dark units of BN4's code are moved (11 November 2026): Hole,
  DrkLine and DrkStage, which dig the Hole panels a DS Navi chip's power
  counts, BN4's Hole now a panel of BN6's engine ([BN4's chips in a
  run](../../multirom/bn4-chips.md), The dark units). DrkVulcn followed
  (12 November 2026), and with it two more of BN4's dark rules the run
  does not take, each left to BN4's own battle in the differential:
  the confusion BN4 gives MegaMan as a fight starts once an attack
  DarkChip is chosen (the owner's call of 12 November 2026: left out
  for now, its source not yet traced), and the dark mood an attack
  DarkChip's use sets for the battle, which keeps Full Synchro from him
  (and the mood 0 a dark MegaMan's battle begins at, by his karma)
  ([BN4's chips in a run](../../multirom/bn4-chips.md), DrkVulcn and the
  Elem chips).
- **Gone with the guest core**: BN5 got MegaMan up at 1 HP after a fall in
  a battle a DarkChip was used in, the darkness fighting with his body
  a while (session 68), and MegaMan said so; BN6's engine has its own
  dark, and that rise does not come with it.

## Dark victories

A Navi beaten in a battle a dark power ran in leaves his DS chip instead of
his usual one. BN4 does so below its karma line, and BN4's Navis have done it
in a run since 20 December 2026. On 24 December 2026 the owner extended it to
BN5's.

BN5 lets 20 of its chips out only while MegaMan is dark: BlakWing and the DS
chips of its 18 Navis and of Django. At any other time the chip is used up and
nothing happens ([Transplanted Souls](../../multirom/souls.md), BN5's dark
gate), and no card says so. Until then they made up 0.7% of a plain find's
chips in BN5's areas and 3% of a prize's, so a run without a DarkChip could
carry one home for nothing.

| Beaten with dark power | What he leaves |
| --- | --- |
| A guardian of either BN5 team, LarkMan, GridMan, or one of BN4's | His DS chip in the Guardian Data, whatever the act |
| A round's Navi in the [tournament](../tournament.md) | His DS chip in the champion's prize. Each round counts for itself |
| BN5's Darkloid on a [dark layer](../liberation/building/par-prize.md) | His DS chip where the par pays a chip. Over par it stays zenny |
| One of BN6's Navis or a legend | The same as always, because he has no DS chip |

MegaMan says with the chip that it only works after a DarkChip.

- **No find holds them.** `xchips_kept_out` takes the 20 out of Mystery Data,
  shops, Servers, Tab's boxes, Battlers, gifts and prizes, as it does BN4's
  dark chips.
- **BlakWing and DjangoDS** have no Navi to leave them, so BN5's flame offers
  both once the run holds a DarkChip or a dark chip of BN4's (`dark_any`), in
  W and in D. Each is about one flame in fourteen. DjangoDS has to stay within
  reach: [SolCross](forms.md) needs it in the Library, and the Program Advance
  CrosOver needs it in D. Neither costs max HP by itself.
- **Any dark power lets them out** for the rest of its battle: a DarkChip of
  BN5's, one of BN6's with a BugFrag, or a dark chip of BN4's
  (`BN6_SOUL_POWER`, `soulmood_chip_refused`). BN5 has twelve DarkChips and all
  twelve make him dark there. A run plays DrkSword, DarkThnd and DrkRecov by
  BN6's rule, which leaves his mood alone, so without this a DS chip won with
  DrkSword wouldn't work after DrkSword. HolyDrem and a Navi's V1 and SP chips
  still shut only while he is dark by BN5's rule.
- **What a dark run gets.** The win costs 20 max HP and the chip asks for a
  dark power again each time. A run without one loses nothing by it, and a run
  that has chosen the dark finds something no other run does.
- **The results screen.** In BN5's rows a Navi's DS chip has four slots of
  twenty at V3 and at SP. A slot of it pays his first chip now, which the rest
  of the V3's row is (`row_chip`, `src/core/xchips.c`).
- **The Library** still counts all 20.
- **BN4's 17 DS chips** play at any time and cost 20 max HP, as before.
