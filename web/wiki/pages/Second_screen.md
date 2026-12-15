---
title: Second screen
summary: The second screen is the PET beside the game on a New 3DS's bottom screen and an Android handheld's second display: the layer's map on the net, and a panel for whichever screen of BN6's the player is on.
categories: PET
sources: docs/releases/v0.27.0.md, docs/GUIDE.md, docs/game/fidelity.md, docs/world/home/second-screen.md, docs/code/screens.md, docs/rom/pet-and-second-screen.md, docs/game/pet.md, docs/game/meta/library.md, docs/online/shared-dive.md, CHANGELOG.md
redirects: Bottom_screen, Two_screens
image: shots/minimap-second.png
caption: A New 3DS: the net on top, the layer's map below
infobox:
  Kind: Display
  Systems: [[New_3DS]] (the bottom screen), [[Android]] handhelds with a second display
  On the net: The layer's map, always open
  Elsewhere: A panel for the screen the player is on
  Since: {{v|0.5.0}}
---
**The second screen** is the PET beside the game, on systems that have two displays: the [[New_3DS]]'s bottom screen, and on [[Android]] a display beside the game's, such as the AYN Thor's lower screen. It follows BN6's screen as the DS games' PETs followed theirs. On the net it keeps the layer's map open; everywhere else it shows a panel for the screen the player is on.

A frame in the colours of BN6's PET screens holds the place, HP, Zenny and BugFrags, and the panel inside it changes with the game.

## What it shows

| The player is | The second screen shows |
| --- | --- |
| On a [[Layers|layer]] | The layer's map: the floor MegaMan has seen, the way on, the services and gates he has come near, and marks on the frame's edge for what he senses |
| In town, Lan's HP or on the title | The PET at home, with MegaMan's face ([[#At_home|At home]]) |
| In the [[PET]]'s menu | The home panel dimmed under an ACCESSING band |
| In the folder editor | The whole folder as BN6's chip icons with their codes, then the folder by code and by element, its Mega and Giga counts, and the Pack |
| On the Custom screen | The chip under the cursor as a large card, with its code, power and text; the enemies with their HP at the foot |
| In a battle | MegaMan's chips, Cross, Beast Out and Full Synchro, and the enemies' names and HP |
| In the NaviCustomizer | The program under the cursor as a card: its shape, whether it fits, and what RUN would bring |
| In the [[Library]] | The chip under the cursor as a card, with the codes it comes in and the run's copies of it, and each game's count |
| In E-Mail | The mail's sender by face and name, its subject and how many mails are new |
| On the status screen | MegaMan's face and the run's record: the layer, the guardians beaten, the viruses deleted, his max HP and the programs on his board |
| In a [[Shops|shop]] or at a trader | The entry under the cursor as a card, and how many the folder and the Pack hold |
| In the [[Net_Square]] | Every [[Emotes|emote and phrase]] as a button, one tap each, with the [[NetPass]] on a tab beside them |
| On a dive of the week's [[DeepNet]] | The crew over the layer's map, a row a crewmate |

Nothing BN6 keeps from the player shows there: not the folder's draw, not an enemy's next move. Every picture is drawn from the player's ROM as the game runs.

## At home

![In Central Town: MegaMan's face, what comes next, and the run](shots/second-town.png)

In town and in [[Lan's_HP]] the home panel names the visit's hour beside MegaMan's name and lists, the most wanted first as the panel's height lets them:

- **Next**: what to do now.
- **The request held**, and how far along it is ("The club: 3 wins in 10 s each, 1 so far"); on a layer too ([[Jobs]]).
- **The ways**, each as MegaMan reads it: "Pink pad: Sky HP (CircusMan)" where he knows the guardian, "???" for one he has not met, "Back:" for a way back.
- **The Net's clock** and **the run's setup**: the net, the folder, the threat.

The New 3DS's panel shows the first three.

## The map

![The same Sky Area map opened with SELECT](shots/minimap-sky.png)

The map is the one SELECT opens over the picture, kept open: on one screen a press opens it until the next, and with two it is always there, the controls and the picture left to the game.

## Notes

- The older 3DS and 2DS are too slow for the game; the New 3DS, New 3DS XL and New 2DS XL run it.
- The ROMs screen is drawn in the second screen's PET frame; a second display stays dark while it is up.

## History

- {{v|0.5.0}}: the New 3DS's bottom screen shows the layer's map, always open.
- {{v|0.9.0}}: an Android handheld's second display.
- {{v|0.10.0}}: the PET beside the game: panels for the folder editor, battles, the NaviCustomizer, shops and traders.
- {{v|0.11.0}}: the home panel, the Library's card, a mail's sender, ACCESSING under the PET's menu.
- {{v|0.14.0}}: the Square's emote palette.
- {{v|0.27.0}}: the lower screen now uses the same isometric map as SELECT, including platforms, service icons and the route.

## Gallery

![The Custom screen's chip as a card](shots/second-battle.png)
![The whole folder](shots/second-folder.png)
![A NaviCust program and what RUN would bring](shots/second-navicust.png)
![A Net Dealer's entry](shots/second-shop.png)
![Dad's dive report by its sender](shots/second-mail.png)
![The status screen and the run's record](shots/second-status.png)
![ACCESSING while the PET's menu is open](shots/second-accessing.png)
![The lower screen follows a battle](clips/two-screens.gif)
