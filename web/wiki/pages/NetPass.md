---
title: NetPass
summary: The NetPass is a key item in Lan's PET that shows, as four stamps, what a player's ROMs open online: the Square for everyone, and NetBattles, trades and the week's DeepNet for the full set of games.
categories: Online
sources: docs/GUIDE.md, docs/online/netpass.md, docs/game/pet.md, docs/world/home/square-gate.md, docs/online/not-yet.md, CHANGELOG.md
redirects: Net_Pass
image: shots/online-netpass-bn4.png
caption: A full pass: four stamps, and every game's slot filled
infobox:
  Kind: Key item
  Reached: **KeyItem** in the PET; **R** on the PET's menu in the [[Net_Square]]; shown at the gate
  Stamps: Square, Arena, Trade, DeepNet
  Square stamp needs: BN6's [[ROMs|ROM]], which every game has
  The other three need: BN6's, [[Battle_Network_5|BN5 Double Team DS's]] and [[Battle_Network_4|BN4's (Red Sun or Blue Moon)]] (USA)
  Since: {{v|0.13.0}}
---
**NetPass** is a key item in Lan's PET that shows what a player's games open online, as four stamps. The [[Net_Square]] itself is open to everyone; [[NetBattles]], [[Trade_Central|trades]] and the week's [[DeepNet]] need the full set of [[ROMs]].

Characters in the Square speak only of stamps. The pass is the one place that names which game earns which.

## The stamps

| Stamp | What it opens | What it needs |
| --- | --- | --- |
| **Square** | Walking, phrases and [[Emotes|emotes]], cheering, cards, the referee's calls, the Board and its posts, reading the trade offers, the week's ranking | BN6 Cybeast Gregar (USA): everyone has it |
| **Arena** | Asking for and taking a NetBattle, a rematch, watching one from the stands | The full set |
| **Trade** | A trade at Trade Central, posting or answering an offer on the trade board | The full set |
| **DeepNet** | The week's DeepNet dive and its place on the Board | The full set |

A pass holds one stamp of four or all four: the three that need the set come together. Without one of them the Square says so in its own way. The referee still calls the channel's battles and does not ask whether to watch; Trade Central's clerk says the pass has no Trade stamp, and the offers still read; the week's portal says the DeepNet is open and that the pass has no stamp for it. **Battle** is on another player's card only where both passes hold the Arena stamp.

## The full set

The full set is every game this version supports online: *Mega Man Battle Network 6: Cybeast Gregar* (USA), *Battle Network 5: Double Team DS* (USA) and *Battle Network 4: Red Sun or Blue Moon* (USA). Put BN5's and BN4's ROMs beside BN6's and all four stamps are yours.

The rule is the same for everyone so that no two players ever meet with different chips to trade or fight with. What touches a collection (a chip traded, a folder fought with, a dive's depth posted) happens only where every collection is whole, and the Square stays one crowd for every game.

## Where it shows

- **In the PET**: **KeyItem**, then **A** on **NetPass**; **A** or **B** closes it.
- **In the Square**: **R** on the PET's menu opens it too; the menu says so (R:NETPASS).
- **At the gate**: while MegaMan asks about going, a strip across the top of the screen shows the pass's level and its four stamps.
- **On a [[Second_screen|second screen]]** (the 3DS's bottom screen, an Android handheld's second display) while you are in the Square: its NETPASS tab.

The pass shows the operator's card, the stamps held ("1 of 4", "4 of 4"), a slot for each game of the set, in or open, and one line that says what an open slot would stamp. Its header reads **Square pass** or, in gold, **Full pass**.

## The stamp moment

![The Online Gate between two WELCOME signs](shots/gate-29.png)

On the first visit after the pass becomes full, the greeter Mr.Prog stamps it: the pass opens and the new stamps land one by one, then its header turns to gold. **A** or **B** lands them all at once. It happens once for each time the set is filled, and it follows the player's ROMs, not a run: the game keeps the most stamps it has seen in `netpass.ini` in its data folder.

## A game joins the set

If a later version supports another game online, the stamps that need it open again until that game's ROM is added; the release notes and the project's site say so ahead of time. BN4 Red Sun joined the set this way in 0.21.0: a pass that was full before shows a new open slot, the greeter says so once, and the stamps land again when BN4's ROM is added. A game that never held the full pass hears nothing new.

BN4's chips go into NetBattles and trades as each is proved to play the same on both sides; one not yet proved stays out.

## On a New 3DS

A [[New_3DS]] reads both extra ROMs since 0.24.1, and its pass is everyone's: full with BN5's and BN4's, it trades and dives the week's DeepNet; with one of the two it holds the Square stamp alone. NetBattles and watching are not offered there whatever the pass holds, because a 3DS cannot run a battle's two games at full speed, and the pass says so.

From 0.21.0 to 0.24.0 a 3DS had room for one extra ROM, and its pass with that one game was a **Trade pass**: the Square's and Trade's stamps, two of four. A 3DS still on one of those versions keeps its Trade pass, and a trade with it stays within the chips both games hold.

## Notes

- A pass's stamp moment plays on the next visit after a ROM is added. A game that loses a ROM and gets it back does not see the moment again.
- On touch the pass has no button of its own: the touch controls' **A** and **B** close it.
- The pass draws MegaMan's face from the player's own ROM as it opens; nothing of it is stored.

## History

- {{v|0.13.0}}: the NetPass, with BN6 and BN5 Team Colonel as the full set.
- {{v|0.21.0}}: BN4 Red Sun joins the full set; the New 3DS, with room for one extra ROM, gets its Trade pass; the PET opens in the Square, so the pass moves from START to **R** on the PET's menu.
- {{v|0.24.1}}: the New 3DS reads both extra ROMs, and its pass is every other system's.

## Gallery

![A Square pass: BN4's slot open, three stamps waiting](shots/netpass-slot.png)
![A full pass before BN4 joined the set](shots/online-netpass.png)
![The PET's menu in the Square, R for the NetPass](shots/online-pet.png)
