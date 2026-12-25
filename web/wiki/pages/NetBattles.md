---
title: NetBattles
summary: A NetBattle is BN6's Practice NetBattle between two players in the Net Square, each with the MegaMan their run built, played with rollback; nothing is won or lost, and others watch from the stands.
categories: Online
sources: docs/releases/v0.28.0.md, docs/releases/v0.25.0.md, docs/GUIDE.md, docs/online/arena-in-brief.md, docs/online/arena/from-square/way-in.md, docs/online/arena/from-square/square-before.md, docs/online/arena/from-square/rematches.md, docs/online/arena/teams.md, docs/online/arena/late-keys.md, docs/online/not-yet.md
redirects: NetBattle, Arena_(online), Team_NetBattles
hatnote: This page is about battles between players. For ProtoMan's netbattle in a run, see [[Rival]].
image: shots/online-battle.png
caption: Two players' MegaMen in the Arena
infobox:
  Kind: Battle between players
  Reached: **Battle** on another player's card in the [[Net_Square]]
  Needs: Two players on systems that support NetBattles
  Players: 2, or 4 as two teams
  Stakes: None: nothing is won or lost
  Systems: Every one that goes online but the [[New_3DS]]
  Since: {{v|0.13.0}}
---
**NetBattles** are BN6's Practice NetBattle fought between two players who meet in the [[Net_Square]], each with their MegaMan as their [[Run|run]] built him. Win or lose, both are back in the Square where they stood, and nothing is won or lost.

## Asking for one

![A challenge sent: the strip at the top, the other's PET ringing](shots/challenge-sent.png)

**A** facing another player's MegaMan shows their card; **Battle** is on it when both devices support NetBattles. Before you ask, the Square shows who is free: a small mark over a player's name says they are in a NetBattle, watching one or at a trade.

Once you ask, a strip at the top of your screen shows their PET ringing, then their half minute to answer running down once they read your challenge; **Call off** on their card takes it back. When someone asks you, your PET rings, a "!" stands over their name, and MegaMan reads you their card before asking whether to take it. Your half minute starts only when the question is up.

Where more than one of your [[Folder|folders]] holds chips, MegaMan asks which goes.

## Rules

Every NetBattle goes by the same rules: your MegaMen as they are.

| Carried into the battle | |
| --- | --- |
| The folder chosen | BN6's chips, BN5's and BN4's that play |
| HP and buster | As the run has them |
| The [[NaviCust]] | Its programs |
| [[Crosses]] and [[Beast_Out]] | On the Custom screen as in a run |
| [[Souls]] | UNITE on the Custom screen as in a run; the other player sees the Soul too |
| [[Program_Advances]] | As in a run |
| [[Colours]] | You see your MegaMan in your look and the other's in theirs |

On the way in, a panel shows each player's name, HP, Crosses and Souls while the two PETs link. On the Custom screen the other player's name stands on a small plate under their MegaMan.

Afterwards a result card shows WIN or LOSE, the HP each side has left, the chips each used and the time fought. It has no Busting Level and no reward: those are a virus battle's.

## Common ground

Both players start the game with all three [[ROMs]], so both can use the chips and Souls in either folder.

The Square lends each player one BugChain `*`, a chip of BN4's that no run gives. It copies the bugs of your NaviCust to your opponent, and DarkNeo needs it ([[Program_Advances#Battle_Network_4]]). Put it back in the Pack before you go home, or your folders go back to how they were without it.

Before a battle begins the two games compare what they built, and during it they compare the battle every second. If the two PETs see the battle apart, it stops for both with a communication error and no result.

## Sets

The result card asks whether to go again with the same player, the cursor on **No**. When you both say Yes, you are back on the Custom screen in about a second, with new hands and the same folders, and the set's score keeps counting ("Set 1 - 0"). No, **B**, or no Yes from the other within half a minute, and you stay in the Square.

The referee by the Arena's ring keeps the count while you go again with the same player, and says how the last bout went as you come back.

## Team NetBattles

![Teaming up from a card](shots/team-up.png)

**Team up** on a player's card asks them to be your partner, and their MegaMan asks before they answer; **Split up** on your partner's card ends it, as leaving does. A Battle between players of two teams is a Team NetBattle, and MegaMan asks how to fight. The other team hears which before it answers.

### One by one

A relay. The one who asked to team up picks who goes first, without seeing the other team's pick; then both orders are shown. The leads fight. The winner stays on with the HP he has left and the loser's partner comes in, until both of one team's MegaMen are deleted. Whoever waits watches the bout from the stands, and between bouts the result card shows the MegaMen still standing and who is next.

### Side by side

All four MegaMen fight on one field, two a side. The one who asked to team up leads on each team, and their partner picks their own chips on their own Custom screen while the leads wait. Once anyone has pressed OK, whoever is still picking has 30 seconds, then the picks so far are taken. The team whose MegaMen are both deleted loses.

A partner fights as a whole MegaMan: folder, HP and buster, the NaviCust's programs, Crosses and Beast Out on their own Custom screen, Program Advances, and UNITE with their own Souls.

If a player leaves, a team match breaks off with no result for either team.

## Rollback

The battle answers your presses at once. Each game runs it without waiting, guessing the other player's buttons, and when the real presses come in otherwise it rewinds the frames that guessed wrong and plays them again. Where the other game's rollback covers the whole trip, your keys go in on the frame you press them. Each system measures how far it can rewind, and each player's delay is set on its own: a game on a slower link or system keeps the delay the other needs, and the near player does not wait on the far one's link. A press that comes too late even for that holds up one player's picture for a moment and never the other's. Where one player's presses keep coming late, that player's own buttons answer up to five frames later until the link is better. Each press also goes to the server over UDP where that gets through, so a lost packet holds back nothing behind it. Only the players' button presses cross the server.

## The connection's badge

The link between two players shows as bars, never as a number: three under 100 ms of round trip, two under 200, else one. In the Square they stand beside a player's card, beside a challenge's question and on the challenger's strip, so the link is known before anyone commits.

In the battle the badge sits at the top right:

| Badge | Meaning |
| --- | --- |
| Three green bars | Steady |
| Two gold bars | A guess was undone, or the battle waited a moment, in the last second |
| One red bar, blinking | The battle is waiting on the other player's presses |

A wait past a second names whose PET the battle waits for. Past ten seconds **B** offers to leave the NetBattle; at twenty the battle stops by itself.

A [[Net_Square#If_the_connection_drops|dropped link]] does not end a battle at once: the server holds it with your place, and once the link is back the two games catch each other up and fight on from the same frame, a relay and two a side too.

## What a loss costs

Nothing. A NetBattle wins no chip, no zenny and no record, and a loss takes nothing: MegaMan comes back to the Square with the HP, chips and folder he went in with, and the run at home is as the gate saved it. A battle that broke off counts neither won nor lost; the referee calls it so and the set's score stays.

## Systems

NetBattles run on computers, phones and tablets, [[PortMaster]] handhelds, the [[Steam_Deck]], the [[Nintendo_Switch]], the [[PS_Vita]], the [[PS4]], the [[PS5]] and in the [[Browser|browser]]. The [[New_3DS]] has none: running both players' GBAs takes it half again a frame's time, so Battle is not offered there. A 3DS still gets the referee's calls and the Board's posts.

Anyone else in the channel on a supported device can watch a NetBattle from the stands, from its first frame however late they came, and cheer; the players hear the cheers from the referee afterwards. [[Net_Square#Watching|Watching]] in the Square has the stands' buttons.

## Notes

- A NetBattle is fought in BN6's own battle engine on the player's own ROM. Each game runs both sides.
- The rollback's guess is the other player's last buttons held, nothing smarter.
- Not yet: NetBattles on the New 3DS. Its two processors would each have to run one GBA, which needs a link between them of the project's own.
- With the player's yes to the [[Anonymous_statistics|anonymous statistics]], a NetBattle's end sends its network numbers (delay, rollbacks, stalls, seconds, how it ended), never a name.

## History

- {{v|0.13.0}}: NetBattles with rollback, in the browser too; the stands.
- {{v|0.14.0}}: Team NetBattles, one by one and side by side; a rematch in about a second with the set's score; the way in's panel, the result card and the link's badge; marks over busy players and a challenge's strip.
- {{v|0.18.0}}: the Switch, the PS Vita, the PS4 and the PS5 battle too.
- {{v|0.21.0}}: BN4 Red Sun joins the full set; BN4's chips go into NetBattles as each is proved.
- {{v|0.24.0}}: a NetBattle rides out a dropped link; each MegaMan fights in his player's colours.
- {{v|0.25.0}}: each player's own delay, down to none; a NetBattle's keys over UDP beside the WebSocket. Game and server both need the new version.
- {{v|0.28.0}}: chips in a carried folder appear correctly on the Custom screen again.
- {{v|0.29.0}}: the Square lends a BugChain.
- {{v|0.30.0}}: a late press holds up one game for a moment and never both.

## Gallery

![A battle in each player's colours, the link's bars at the top right](shots/netbattle-looks.png)
![A relay's order: who goes first](shots/relay-order.png)
![A side-by-side match's result](shots/team-win.png)
![A team match watched from the stands](shots/stands-team.png)
![Two a side](clips/side-by-side.gif)
![A rematch](clips/rematch.gif)
