---
title: Hosting a server
summary: Anyone can host a Net Square: the server is one small program that needs no ROM and nothing set, started on a computer for a LAN party or on a server with a domain for a Square that stays up.
categories: Online
sources: docs/releases/v0.25.0.md, server/README.md, docs/GUIDE.md, docs/code/server.md, shared/online/README.md, deploy/selfhost/compose.yaml
redirects: Host_a_server, Self-hosting
hatnote: For what a server is and keeps, see [[Servers]].
infobox:
  Kind: Guide
  Reached: The server's downloads on the project's [releases page](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases/latest)
  Needs: No ROM. A computer with Windows, Linux or macOS, or Python 3.11; for the browser and the 3DS, a domain and HTTPS
  Port: TCP 8765, and UDP 8765 for a NetBattle's keys
  Players: 8 a channel, 64 a server by default
  Since: {{v|0.13.0}}; nothing to set since {{v|0.16.0}}
---
**Hosting a server** gives you a [[Net_Square]] of your own: one small program, no ROM and nothing to set. Pick how far it should reach: your own network, friends over the internet, or a server with a domain that stays up.

## What it needs

The server is a program of its own, written in Python, and it never runs the game, holds a ROM or sees a save. Each release of the game brings it in six archives:

| Archive | Runs on |
| --- | --- |
| `cyberworld-server-windows-x64.zip` | 64-bit Windows 10 or 11 |
| `cyberworld-server-linux-x86_64.zip` | x86-64 Linux |
| `cyberworld-server-linux-arm64.zip` | ARM64 Linux, a Raspberry Pi on its 64-bit system too |
| `cyberworld-server-macos-arm64.zip` | An Apple Silicon Mac |
| `cyberworld-server-macos-x86_64.zip` | An Intel Mac |
| `cyberworld-server-python.zip` | Anywhere else with Python 3.11 or newer (`python3 cyberworld-server.pyz`) |

The native archives need no Python installed. A server and its games must be of the same release: update the server with the game.

## On your network

For a LAN party, or friends on the same Wi-Fi.

1. Download the server for your computer from the [latest release](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases/latest).
2. Unzip it and start `cyberworld-server`. On Windows, double-click `cyberworld-server.exe`, and when Windows asks whether to let it through the firewall, allow it on private networks. On a Mac, macOS stops a downloaded program it cannot verify the first time: **System Settings**, **Privacy & Security**, **Open Anyway**.
3. It says where players come in:

```text
The Net Square "Cyberworld Endless" is open on port 8765.
Players give the Mr.Prog at the gate in Lan's HP, on this network:
  ws://192.168.1.20:8765
  ws://localhost:8765  (a game on this computer)
```

Each player then talks to the Mr.Prog beside the gate in [[Lan's_HP]], chooses **ANOTHER SERVER** and types that address; `192.168.1.20` alone is enough. Then everyone steps on the gate.

Leave it running while you play; Ctrl+C closes the Square. What it keeps (its key, bans and the week's Board) is in `server-data/` in the folder it started in and carries over to the next start and the next version. Keep that folder, and never share it.

A [[Browser|browser]] game cannot come in this way: a page served over HTTPS reaches only Squares with HTTPS. For browser players, use the last way below.

## For friends over the internet

Two ways, neither needing a server of its own.

- **A private network** such as [Tailscale](https://tailscale.com) or [ZeroTier](https://www.zerotier.com): you and your friends join the same one, and they type your computer's address on it. Tailscale's addresses count as your own network, so the address alone reaches the Square, and no port is opened on your router.
- **A forwarded port**: forward TCP port 8765, and UDP 8765 for a NetBattle's keys, on your router to the computer the server runs on, and give players `ws://YOUR-PUBLIC-ADDRESS:8765`. This link is not encrypted and browser players cannot use it; a Square that is always up is better on a server.

## On a server, with a domain

For a Square that stays up, and that browser players and the [[New_3DS]] reach too. It needs a Linux server with Docker (a small VPS does), a domain or subdomain whose DNS record points at it, and ports 80 and 443 open to the internet, with UDP 8765 for a NetBattle's keys (without it they go over the WebSocket alone). In an empty folder on it:

```sh
curl -fsSLO https://raw.githubusercontent.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/main/deploy/selfhost/compose.yaml
echo "DOMAIN=square.example.com" > .env
docker compose up -d
```

Players then type `square.example.com` at the gate, and `https://square.example.com/health` says the Square is up. The Compose file starts three containers: the server, its daily backup, and Caddy, which gets the HTTPS certificate from Let's Encrypt, renews it and keeps no access log, so no player's address is written down.

`docker compose pull && docker compose up -d` updates it; what the server keeps stays in its volume. Without Compose, the image alone (`ghcr.io/saschb2b/cyberworld-server`) serves an unencrypted Square on port 8765 for a network of your own.

## Settings

None is needed. To change one, copy `server.example.ini` from the archive to `server.ini` beside the server, edit it and restart; with Docker, the same names go into `.env` or the environment.

| Setting | Default | What it does |
| --- | --- | --- |
| `name`, `motd` | Cyberworld Endless, Welcome to the Net Square | The Square's name and welcome |
| `seed` | 120 | Another Square: its plaza's shape and landmark, and its own week's [[DeepNet]] |
| `port` | 8765 | The TCP port |
| `capacity`, `player_cap` | 8, 64 | Players in a channel, and in the Square; another channel opens as one fills |
| `trading`, `arena` | on | [[Trade_Central]] and [[NetBattles]] |
| `transfers`, `sync` | on | [[Saves]] sent by a code, and saves kept in step |
| `origins` | The project's site | The browser pages whose game may come in |
| `maintenance` | empty | A line that turns every game away at the gate, read out by its keeper (`until 14:00 UTC`) |

Free text cannot be switched on: the Square speaks in fixed phrases and [[Emotes|emotes]] only, and a server set otherwise does not start.

## Moderating it

Your Square, your rules: write them where your players read them, as the official server does its own ([[Servers#Rules_and_moderation]]).

Moderation is the server's own command line, on the computer it runs on; there is no way in from outside. `--admin list` shows who is connected, by their public identity on your server, and a moderator can then:

| Command | What it does |
| --- | --- |
| `mute`, `unmute` | No phrases or emotes; walking and cards stay |
| `kick`, `unkick` | Out for ten minutes, or up to seven days |
| `ban`, `unban` | Out until lifted |
| `hide`, `unhide` | A dive off the week's Board |
| `forget` | A player's request to be removed: their trades, Board entries and log lines |

A player is known only by a key their game made for your server, so a ban can be got round with a new key; a `whitelist` of identities is there for a Square that needs stricter admission.

## Keeping it

The server's state folder holds its secret (`identity.key`), its moderation and its Board. Keep it across updates and never publish it: losing the secret changes every player's identity on your server, which undoes bans and players' own blocks, and starts another week's DeepNet. The server prunes its logs by itself, at its start and every hour, to the days set in `server.ini`, and `--backup DIR` archives the state once a day.

## Notes

- Everything a host can set and run, with the official server's deployment, is in the server's own guide: [Host your own Net Square](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/blob/main/server/README.md#host-your-own-net-square).
- What crosses between a game and a server, message by message, is the wire's own document: [shared/online/README.md](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/blob/main/shared/online/README.md).
- A host sees what any server sees ([[Servers#What_a_server_keeps]]) and can keep a log of who came under which name; say what you keep.
- A modified game can claim another HP or depth: a card and a Board entry are information, not proof.

## History

- {{v|0.13.0}}: the server ships with the game, as archives and a Docker recipe.
- {{v|0.16.0}}: nothing to set: started with no settings it names its own address, and a Compose file brings a Square with HTTPS up in three commands; the server's image is published with each release.
- {{v|0.22.0}}: servers hold saves sent by a code and saves kept in step.
- {{v|0.25.0}}: UDP 8765 beside TCP, for a NetBattle's keys.
