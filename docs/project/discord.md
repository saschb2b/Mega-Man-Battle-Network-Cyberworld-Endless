---
type: Process
title: "Discord"
description: "The project's Discord server, the open place to talk beside GitHub: its permanent invite, its channels, forums, roles and onboarding, the rules it keeps (bugs to GitHub, no ROMs), its moderation, where the site links it, the post each release makes there itself and the week's DeepNet's post every Monday."
tags: [project, community, discord]
generated: { by: claude-code/claude-opus-5-5, at: 2026-11-30T22:30:00Z }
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
may mention, to find an opponent); a third, DeepNet pings, is the owner's
to add for [the week's post](#the-weeks-deepnet-there). Onboarding asks what a player is there for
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
- A donation is support for the maker, never a price: no early build,
  content or perk in the game, and no ask inside it. Player-facing text
  names "the Net Square's server and the tools" as what it pays for.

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
November 2026 over a bot; [Working through the owner's Chrome](owners-chrome.md)
has what the pages take by script): the discord-sweep skill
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

After a release, what it resolved is answered where it came from (the
owner, 30 November 2026): one line in his voice with the version and the
release's link, drafted for his OK; a forum post then gets **Solved**
where it is a help post, and is **closed**. Closing archives a post, out
of the forum's list but readable and searchable, and it opens again by
itself when anyone writes in it, so a fault that came back is heard. A
post holding several ideas stays open while one of them is. Locking stays
for Not planned. How it is done is the discord-sweep skill's section 8.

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

A release with a trailer on YouTube gets a second message right after
its post: the video's link alone, which Discord plays in place (the
owner, 30 November 2026: "I want my discord guys to see the youtube
video"). The link is read from the table in [YouTube](youtube.md) as
`dev` holds it, since the tag's own copy predates the upload. A trailer
is mostly uploaded after the tag, so the release's post goes out
without it; once its row is on `dev`, `gh workflow run
discord-release.yml -f tag=vX.Y.Z -f video_only=true` posts the video
alone, and it too wants **Publish** pressed.

## The week's DeepNet there

[The week's net](../online/weekly-net.md) turns every Monday 00:00 UTC,
and its turn is the server's weekly event (the owner, 29 November 2026,
to give the community something that comes round). The post is there to
push the week's net: a confident invitation whatever last week's Board
held, never an apology for a short list (his direction, the same day).
One message in
`#net-square`, from `tools/discord_week.py`, which
`.github/workflows/discord-week.yml` runs on Mondays at 00:20 UTC: the
new week is open, its dates, "how deep do you get?" and when it closes (a
time Discord shows each reader in his own), last week's top three "as
reported" with layer and minutes as the mark to beat, this week's Board
as open to take ("the board is open -> nobody has posted yet, first dive
leads"), the way there (the gate in Lan's HP, the portal by the Board,
the full NetPass a dive needs) and an invitation to show a dive's picture
in the post's thread. It is plain text in the owner's voice, lowercase,
with "->", no embed and no picture. With two entries it says "top two",
with one "last week's best", and with none it says nothing of last week:
the open board is the whole of it. It never counts how few dived (the
count stands only where more dived than the three shown). About three
dives a week were posted in November 2026; that is the number the post
is there to move, no reason for it to hold back.

What it reads is the official server's `GET /week` (server/README.md),
the Board's own words over HTTP. The tool holds the answer to what a
week's is before a word of it is posted: whole numbers, the week it is
now, three entries at most, each name one the server's HELLO takes
(letters, digits, space, `_` and `-`, sixteen at most), so nothing else
can reach the channel through it. Where the server does not answer in
three tries, or answers something else, nothing is posted and the run
fails; Discord stays quiet and the run's log says why.

The rules it keeps, the server's own on what nags: one post a week, and a
ping only for the DeepNet pings role, which a member gives himself. A
layer on the Board is a claim a modified game can make, so a rank earns
nothing: no prize, no role, no reward, there as in the game.

A name on the Board is the one thing a player writes himself, and the
post shows it unread. A moderator who takes an entry down (`--admin hide
IDENTITY --week N`, server/README.md) before Monday keeps it out of
`/week` too; a post that went out with a name it should not have is
deleted by hand.

It needs two settings on the repository, neither in git: the secret
`DISCORD_WEEK_WEBHOOK`, `#net-square`'s webhook's address (without it the
tool reads and sends nothing, and the run is green), and the variable
`DISCORD_WEEK_ROLE`, the DeepNet pings role's id (without it the post
pings nobody). `python3 tools/discord_week.py --dry-run` prints the post
from the server's answer, `--dry-run --from tests/discord_week/three.json`
(or `one.json`, `none.json`) from an answer kept in a file. `gh workflow
run discord-week.yml` is a dry run too; `-f dry_run=false` posts, for a
Monday whose post is missing.

A week is posted once. The tool's `--posted FILE` writes the week sent
and its message's id to the file, and a run that finds this week there
sends nothing; the workflow keeps the file in a cache under the week's
number (`discord-week-N`). So a run by hand and the schedule GitHub
starts late after it post one message between them, which the first
Monday, 30 November 2026, would have needed: the schedule had not
started ten minutes past its time, the week was posted by hand, and
nothing held a late run back. `-f again=true` posts a week a second time
on purpose. The cache is the default branch's, so a run by hand goes
from `main` (as `gh workflow run` does unasked); GitHub drops a cache
unread for seven days, long after its week, and may drop one sooner
where the repository's caches outgrow their room, which would let a week
through twice. GitHub runs a schedule from the default
branch alone, so the Mondays begin with the release that takes the
workflow to `main`, and it may start a run late.

What the owner sets up once:

1. The official server redeployed on a build that answers `/week`
   (`curl -s https://cyberworld.saschb2b.com/week`).
2. A webhook on `#net-square` (the channel's settings, Integrations), its
   address set as the secret: `gh secret set DISCORD_WEEK_WEBHOOK`.
3. The opt-in role, DeepNet pings (recommended: without it the post
   reaches only who happens to look into the channel), with no
   permissions and not for members to mention (as Release pings is),
   added to Onboarding's "Which pings do you want?"; its id as the
   variable: `gh variable set DISCORD_WEEK_ROLE --body ID`.
4. Members allowed to start a thread on a message in `#net-square`
   (Create Public Threads): a webhook cannot open one in a text channel
   (Discord's Execute Webhook takes `thread_name` in forum and media
   channels alone), so the first diver to answer starts the week's.
5. Discord's own recurring scheduled event (recommended), "The week's
   DeepNet", weekly from Monday 00:00 UTC, its place `#net-square`: it
   keeps the week at the top of the server's channel list and in its
   events all week, where the post scrolls away, and lets a member press
   Interested for Discord's own reminder, a second opt-in beside the
   role.
