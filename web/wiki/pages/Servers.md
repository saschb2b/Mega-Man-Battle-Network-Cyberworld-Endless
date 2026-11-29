---
title: Servers
summary: A server holds one Net Square with its channels, moderators and week's DeepNet; the official one asks for no account, never sees a ROM or a save, and anyone can run another.
categories: Online
sources: docs/GUIDE.md, server/README.md, docs/online/server-and-wire.md, docs/world/home/square-gate.md, docs/code/server.md, docs/online/not-yet.md
redirects: Server, Official_server
hatnote: For running one, see [[Hosting_a_server]].
image: shots/gate-keeper.png
caption: The gate's keeper says what the server sees before the first visit
infobox:
  Kind: Online service
  Reached: The gate in [[Lan's_HP]]; its keeper sets which server it leads to
  Needs: No account, no e-mail; BN6's [[ROMs|ROM]] in the game, none on the server
  Official server: Run by Saschb2b at cyberworld.saschb2b.com
  Players: 8 a channel, 64 a server by default
  Since: {{v|0.13.0}}
---
**Servers** are the small programs that hold a [[Net_Square]]: each has its own channels, its own moderators and its own week's [[DeepNet]]. The game's gate leads to the official one unless its keeper is told another address, and anyone can [[Hosting_a_server|host one]]: the server comes as ready builds for Linux, Windows and macOS and as a Docker image.

A server never runs the game. It passes on where players stand, the phrases and emotes they send and their public cards, settles [[Trade_Central|trades]], pairs players for [[NetBattles]] and hands their button presses on. It holds no ROM and sees no save.

## The official server

The official server is the Square the gate offers first. Saschb2b, who makes Cyberworld Endless, runs and moderates it on his own server. It is a hobby server with no guarantees: it can go down for an update, a fault or for good without notice. A [[Run|run]] never depends on it, since nothing in the Square changes a run but a traded chip.

It asks for no account and no e-mail. Your identity on it is a key your game makes on your device for that server alone: the server gets a token made from the key, never the key, and turns it into a public identity that means nothing on another server.

## What a server keeps

While you are there, a server sees the address your game connects from, the name you chose, where MegaMan stands and his public card (HP, buster, Crosses and Souls, depth, title marks, the NaviCust's board). The address is written nowhere.

What the official server writes down, and for how long:

| What | What it holds | Kept |
| --- | --- | --- |
| The trades' log | Each trade: when, both public identities, the chip each gave | 14 days |
| The week's Board | Your best dive of a week: public identity, name, layer, act, minutes | 2 weeks |
| A dive's traces | Where a dive ended and to what, a phrase left on a layer, the first to open a Mystery Data, the quickest busts; with public identity and name | 2 weeks |
| Moderation | A ban, mute, kick or hidden Board entry: public identity, when, the moderator's note | A ban or mute until lifted, a kick until it ends |
| The roster | Public identity, name and channel of each player connected | While you are connected |
| Daily totals | Counts for a day: joins, how many different players, the most online at once, trades, NetBattles, battles watched, dives posted. No names and no identities; anyone can read them at the server's `/stats` | 365 days |
| Backups | The server's own secret, moderation and the Board | 14 days |
| Saves kept in step | Saves your game sealed before sending, which the server cannot open ([[Saves]]) | Until your game drops them, or 180 days unused |

Everything else stays in memory and goes when you leave or the server restarts: where you walk, your card, the phrases you send, your trade offers, trades in progress and your NetBattles' inputs. A save sent by a code is held in memory alone, sealed, for 15 minutes at most.

These are the official server's settings. Another server may keep more or less, and its host says so: a host can, for one, keep a log of who came under which name, which the official server does not.

## What a server never keeps

- A ROM, or any byte of one. Chips are numbers to it.
- A save it can read.
- An account, an e-mail address or a password.
- Free text: there is none in the Square, and the server refuses to start with it switched on.
- On the official server, a log of who came and went.

## Choosing a server

Talk to the Mr.Prog beside the gate in Lan's HP. He says where the gate leads, as a place, and offers:

- **OFFICIAL SQUARE**: he asks first, the cursor on **No**.
- **ANOTHER SERVER**: type its address as its owner gives it, `host` or `host:port`. A Square on your own network needs its address alone, `192.168.1.20` say: an address that can only be on your own network is taken as a Square started there with nothing set.
- **MY NAME**: the name other players see.

The first time a server is used, the keeper says what it sees and asks before you go. The game keeps the choice, the name and each server's key in `network.ini` in its data folder.

Each server is a world of its own: its plaza and landmark, its channels, its Board and its week's DeepNet are not another server's, and a block or a ban does not carry over.

## Versions and maintenance

A game and a server must speak the same version of the online protocol, and the gate's keeper says which side is behind.

| The gate says | What to do |
| --- | --- |
| A newer version is out | The server is newer than your game: update the game |
| The Square's server is behind | Your game is newer: its host has to update the server |
| The Square is under maintenance | Its host has closed it for a while; the sign on the gate says until when |
| No answer | The server is down or the address is wrong |

## Rules and moderation

The official server's rules are short. Players speak in fixed phrases and emotes only, a burst of three and then one a second. A name is up to 16 letters, digits, spaces, `-` and `_`. A name meant to offend or to pass for a moderator, phrases or emotes sent to flood or pester, a modified game and coming back after a ban get a player muted, kicked or banned, the least that stops it first.

There is nothing to report, since nothing can be typed: to stop seeing someone, block them from their card, which works at once and needs no moderator. A moderator can take a name off the week's Board.

On another server, its host sets the rules.

## Removing your data

The server knows you only by your public identity. To leave, stop visiting, or delete `network.ini` from the game's data folder: the gate asks your name again and you have a new key, so a new identity, and what the old one left goes by itself within the times above.

On request the moderator removes it sooner: open an issue on the project's [GitHub page](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/new) titled "Net Square: remove my data", with the name your dives show on the Board, never your `network.ini`. A ban or a mute stays while it lasts.

## Notes

- The full policy is in the server's own guide: [The official server](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/blob/main/server/README.md#the-official-server).
- The game's [[Anonymous_statistics|anonymous statistics]] are apart from any server: with the player's yes they say whether a visit was to the official server, never a server's address.
- The browser build reaches only servers with HTTPS, and only those whose host allows the page it is played from; the official server allows the project's site.

## History

- {{v|0.13.0}}: the official server and its policy; the server as a program anyone can host.
- {{v|0.16.0}}: a server needs nothing set to start, and a Square on your own network is reached by its address alone.
- {{v|0.22.0}}: servers hand saves between a player's systems, sealed, by a code or kept in step.
