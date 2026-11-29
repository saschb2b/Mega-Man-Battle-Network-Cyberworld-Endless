---
title: Discord presence
summary: On Windows, Linux and macOS, with the Discord app open on the same computer, a player's friends on Discord see that they play Cyberworld Endless and how far the run has come; Options switches it off.
categories: Setup, Options
sources: docs/GUIDE.md, docs/engine/discord.md, docs/code/discord.md, src/discord/discord_text.c
image: shots/options-discord.png
caption: The Discord line on Options' Game page
infobox:
  Systems: [[Windows]], [[Linux]], [[macOS]]
  Needs: The Discord app open on the same computer
  Talks to: That app alone, never a server
  As it comes: On
  Off switch: [[Options]] › Game › Discord
  Since: {{v|0.23.0}}
---
**Discord presence** shows a player's friends on Discord that they play Cyberworld Endless and how far the [[Run|run]] has come, on the player's profile and in the member list. It works on Windows, Linux and macOS while the Discord app is open on the same computer, and the **Discord** line of [[Options]] switches it off.

## What friends see

| The player is | Discord shows |
| --- | --- |
| On a [[Layers|layer]] | **Layer 14 · Sky Area** (the short net: **Layer 7 of 10**), and **Exploring**, **Busting viruses**, **Fighting ElecMan** or **Dueling ProtoMan**, with the run's [[Threat|threat]] where it has one |
| [[Home]] between acts | **Home · layer 4 next**, and the town or **Lan's HP** |
| In the [[Net_Square]] | **In the Net Square**, and **Online** or **NetBattling** |
| On the title, the setup, a run's summary | **On the title screen**, **Setting up a run**, **Run over on layer 14** or **Won the run on layer 10** |

With it come the time played this session, the player's best layer and runs on the picture's tooltip, and a **Get Cyberworld Endless** button for the friends.

## What it talks to

The game talks only to the Discord app on the same computer, over the app's local pipe, never to a server of its own: no account, no library, and no network request of the game's. Discord shows what it is handed as its own **Activity Privacy** settings allow, so the switch there hides it too.

Nothing shows when Discord is closed, and nothing waits: the game looks for it again every 20 seconds. The Flatpak can reach both the Discord app and Discord's Flatpak.

## Turning it off

**Discord** on Options' Game page switches it off and on again (`discord = off` in `settings.ini`). Off clears it at once.

![The line switched off](shots/options-discord-off.png)

## Other systems

The handhelds, the consoles, the phones and the browser have no Discord beside them, and no line in Options.

## History

- {{v|0.23.0}}: Discord's presence on Windows, Linux and macOS.

## See also

- [[Community]], for the project's Discord server
- [[Anonymous_statistics]], for what the game sends and to whom
