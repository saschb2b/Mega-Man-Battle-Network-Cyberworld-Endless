---
type: Process
title: "Discord"
description: "The project's Discord server, the open place to talk beside GitHub: its permanent invite, its channels, forums, roles and onboarding, the rules it keeps (bugs to GitHub, no ROMs), its moderation, where the site links it, and the post each release makes there itself."
tags: [project, community, discord]
generated: { by: claude-code/claude-fable-5-2, at: 2026-11-29T20:59:02Z }
---

# Discord

The project's Discord server, made 19 November 2026, is the open place
to talk about the game: runs and folders, NetBattles, help and ideas.
GitHub stays where the work is tracked: a bug goes to the
[issues](https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/issues/new/choose)
whatever was said about it on Discord, and the server's rules and its help
forum say so (the owner: GitHub is the primary place, "especially for
bugtracking"; Discord is for the more open conversation that GitHub's
Discussions and Reddit only partly gave).

The invite is <https://discord.gg/mfZyWFvyfG>, made never to expire and
without a limit of uses. The README's top row, every page's footer on the
site (English and Japanese), the download page's line on questions and
runs, the wiki's [Community](../../web/wiki/pages/Community.md) article and the
[player's guide](../GUIDE.md)'s Follow updates and the [itch.io page](itch.md)'s Links (from 0.23.0) link it; the home pages
name it in their `sameAs` too. On GitHub, a question in the Discussions'
Q&A, "Is there a Discord server?" (#701), holds the invite as its
accepted answer.

## The server

Community mode is on, so it has a rules channel, a followable
announcements channel, forums, Onboarding and a Server Guide. Its
language is English; the owner's Discord client is German, so its
settings read in German there.

| Category | Channels |
| --- | --- |
| Start here (read-only but for `#welcome`) | `#rules`, `#announcements` (an announcement channel other servers can follow), `#links`, `#welcome` (Discord's join notices and their waves, the one channel there members can post in) |
| Community | `#general` (the game and anything around it, the original games too), `#net-square` (opponents for NetBattles, trades, the week's DeepNet), `#runs-and-folders` (runs, folders, NaviCust setups, screenshots and clips) |
| Help & ideas | `help-and-bugs`, a forum whose posts need a tag: Solved, Bug?, Setup & ROM, Saves, Online and one a system; `ideas`, a forum with a tag a topic and two only mods set, On GitHub (made an issue) and Not planned |
| Development | `#dev-log` (what is being worked on, in pictures, and talk about the source, ports and reverse engineering) |
| Voice | Lounge |
| Mods (private) | `#mod-chat`, `#mod-log` (AutoMod's, the raid protection's and Discord's community messages) |

Roles: Developer (the owner), Moderator (messages, threads, timeouts,
kicks, bans, the audit log), Contributor, Supporter, and two a member
picks in Onboarding, Release pings and NetBattle pings (the one anyone
may mention, to find an opponent). Onboarding asks what a player is there for
(runs, online, development, voice) and which pings they want; the Server
Guide's tasks are saying hi, showing a run, getting the game, finding a
NetBattle and reading the rules.

The layout is as wide as the talk (the owner, 29 November 2026). Ten days
in, 45 messages of 17 people were all in `#general`, runs, questions and
the original games alike; `#screenshots-and-clips`, `#net-square` and
`#battle-network` had none, and one player's bug reports with their
pictures went to `#runs-and-folders`, nothing being named for bugs. So
the two empty channels of sharing and of the original games went (into
`#runs-and-folders` and `#general`), `help` became `help-and-bugs`,
`#dev-talk`, where only the owner posted his work in pictures, became
`#dev-log`, and `#net-square` moved up under `#general` for what is to
happen there each week. One busy room makes people post; a topic gets a
channel of its own again once it crowds `#general`.

Arrivals have a room of their own for the same reason. Of 104 rows read
in `#general`, 59 were Discord's "joined" notices with their wave
button, and they pushed the talk off the screen. The server's system
messages channel is `#welcome` since 29 November 2026 (Server Settings,
Engagement), the welcome message and the sticker prompt left on: the
joins stay there to be seen and greeted, and `#general` holds what
people write. The Server Guide's first task still sends a newcomer to
`#general` to say what they play it on, which is talk, not a wave.

## Support there

The server asks for nothing aloud (the owner, 29 November 2026): the way
to help is there to be found, and said only where there is news.

- `#links` ends with one line, "free, and it stays free. want to help
  with the server? -> buy me a coffee", the page being
  <https://buymeacoffee.com/saschb2b>.
- The Supporter role is the thanks for it: gold, a group of its own in
  the member list, no permission and no channel beyond anyone's. The
  owner gives it by hand to a member of the page's Supporter level who
  says who they are; it is never a paid part of the community.
- A release's post carries the notes' closing line of support, as the
  [itch.io](itch.md) devlog does. No bot repeats the link, and nothing
  about money pings anyone.

## Moderation

Members need an account older than five minutes, and may not mention
everyone or make emoji and events. Discord's raid protection, CAPTCHA and
DM spam filters are on, and media from every member is scanned. AutoMod
blocks spam, mass mentions, slurs and sexual content, and a rule of the
server's own, No ROM links, blocks the names of ROM sites with a message
that the game runs from the player's own dump, as the rules' second point
says ([What is original, generated or adapted](../game/fidelity.md) has
why the project carries no game data). Requiring two-factor
authentication for moderators waits on the owner's account having it.

## Posts there

What the owner's account posts on the server is in his own voice:
short, lowercase, "->" for what follows, no headings. The rules, `#links`
and the first announcement were written that way. A new version is
news for `#announcements`, beside its devlog post on [itch.io](itch.md)
and its trailer on [YouTube](youtube.md); a post there is still the
owner's to approve.

## From Discord to GitHub

What players report and propose on the server becomes issues by a sweep,
run on request through the owner's signed-in Chrome (his choice of 21
November 2026 over a bot): the discord-sweep skill
(`.claude/skills/discord-sweep/`, [Tools and skills](../code/tools.md)
has its files) is how it goes. It reads `#runs-and-folders`, `#general`
and the two forums, saves the reports' pictures to `pr-media` under
`issues/discord-DATE/` (Discord's own links expire), and files one issue
a fault and one an idea, each with the player's words, their handle, the
message's link, leads into the code and the docs, and its labels. An
issue's link to the message is also the sweep's memory: a message an
issue links is done.

Back on the server, an idea's thread gets its ticket's link as a comment
from the owner's account and the forum's On GitHub tag (the owner, 26
November 2026); Not planned stays his to set. A bug report gets its
issue's link as a reply to the message, the link alone (the owner, 29
November 2026); a question back to a player is drafted in his voice,
and he posts it. A sweep
files and reports; it starts no fix unless asked. The first sweeps:
issues 731 to 734 (21 November), 835 to 842 and 846, 912 to 914 (25
November) and the ideas forum's first eight, 915 to 922 (26 November).

## Releases there

Each release posts itself in `#announcements`: `release.yml` calls
`discord-release.yml` once the release is published, which runs
`tools/discord_release.py TAG`. The post is made from the players' notes
([Release notes](../releases/overview.md)), as the GitHub release and the
[itch.io](itch.md) devlog are: a ping for the Release pings role, then an
embed with the notes' headline, their lead paragraph, each section with
its entries' titles (eight a section, the rest counted), the release's
16:9 cover (the devlog's, `tools/itch_art.py`) and the systems it runs on,
and buttons to the download page, the browser build and the full notes
(where a webhook refuses buttons, the same links in its text). From
0.23.0 it takes the place of GitHub's own card, which Discord's `/github`
endpoint made from the repository's webhook: a title and a link, no
ping. `python3 tools/discord_release.py vX.Y.Z --dry-run` prints the post
and writes its cover to `.build/discord/`; `gh workflow run
discord-release.yml -f tag=vX.Y.Z` posts a release whose post is missing.

It needs two settings on the repository, neither in git: the secret
`DISCORD_RELEASES_WEBHOOK`, the channel webhook's address (the owner sets
it, `gh secret set DISCORD_RELEASES_WEBHOOK`; without it nothing is sent),
and the variable `DISCORD_RELEASE_ROLE`, the Release pings role's id
(without it the post pings nobody). A webhook's post in an announcement
channel reaches the servers that follow it only once someone presses
**Publish** on it: the owner does, after each release (a webhook cannot
publish its own posts; a bot could, later).
