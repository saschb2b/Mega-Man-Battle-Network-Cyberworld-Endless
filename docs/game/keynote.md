---
type: Design
title: "SciLab's keynote"
description: "The show that introduces what the game adds to BN6's PET (`src/director/keynote_show.c`): a mail from SciLab once a player's first run is over, a hall of our own played by BN6's own characters, who gets it and how often, its scenes, and how the run is kept meanwhile."
tags: [game, pet, home, onboarding]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-23T20:20:00Z }
sources:
  - resource: src/director/keynote_show.h
  - resource: src/director/keynote_script.c
  - resource: src/director/keynote_words.c
  - resource: src/director/keynote_news.c
  - resource: src/director/keynote_mail.c
  - resource: src/map/hall_draw.c
  - resource: src/emu/rom_undo.h
---

# SciLab's keynote

SciLab shows its new PET the way a phone maker shows the year's phone. Dad
runs onto a stage, late, and tells a full hall about fast forward, the
map, MegaMan's colours, the Virus Den, the Jukebox, the Emblems, the Net
Square and, as his one more thing, the [Data Capsule](data-capsule.md).
All of it is there in the game, and the screen behind him says where.

The owner asked for it on 22 December 2026, for two things: a laugh, and
that everybody knows from the start what this game adds to BN6. New
players hardly ever found some of it. The Jukebox is an item in a menu,
the Den a ring in Lan's HP.

## Its mail

BN6 brings news by mail, so this does too. MegaMan is out on the Net after
the title, whatever he had to say there is said, and for 40 frames nothing
else goes on. Then the PET rings in BN6's own box ("\*beep beep!\*", its
effect and its sound), MegaMan says who wrote, and the capsule offers it:
NEW MAIL, The new PET, WATCH on its button. The mail is a week old, he
adds, and SciLab still had their old address, so the show is from before
[the Net was copied](base-camp.md).

It waits until a player's first run is over. That run begins with Dad up
all night, and minutes later he stood on a stage in good spirits. The
owner let it wait on 24 December 2026. For the same reason no mail comes
at a start that tells a scene. Whoever played before there was a story
sees that night first, and hears of the show one start later.

| | |
| --- | --- |
| A player's first run | nothing yet, and no letter in E-Mail |
| A new run after it | in Lan's HP, after MegaMan's greeting there |
| A run that goes on (CONTINUE, SAVES) | where he stands, on a layer or in Lan's HP |
| A start that tells a scene | the next one |
| Seen once, in any run | never told of again |
| Left unwatched | the next two starts the capsule alone offers it, then nothing does |
| From then on | in every run's E-Mail, from SciLab, with NEW while it is unseen |

The owner's rule is that a player needs to see it once, and that those
with a run under way are not left out. So the note of it is the profile's
(`Profile.keynote`), not the run's. The show counts as seen as it begins:
a player who skips it has seen what they wanted. Where its hall finds no
memory the capsule says so ("Not enough memory"), the run goes on where
it was and the mail stays unseen.

Its letter in E-Mail, read and closed, plays it again, from Lan's room as
from a layer. In the [Net Square](../online/overview.md) the capsule
says "Watch it back home", since the others there go on meanwhile. The
[week's dive](../online/shared-dive.md) is never told of it and does not
play it: its clock runs.

## The show

About two and a half minutes for a reader, in BN6's own chat boxes, which
A pages and B hurries. START skips all of it from its first second. SKIP
shows with START's key for four seconds, and again on any other button.
Fast forward works, on the show as in it.

| Scene | On the screen | What happens |
| --- | --- | --- |
| `start` | | The hall fills, the lights go down, Dad is late and wishes a good morning. It is evening |
| `pet` | PET 27 | Chaud says it looks like PET 26. It is bluer |
| `time` | FAST FORWARD | An old man crosses the stage, then does it again with fast forward on |
| `map` | MAP | Everybody's mark in the hall, and one in the last row: Wily, just looking |
| `colours` | COLOURS, PET > COLOURS | MegaMan in six of his colours. He stays pink |
| `virus` | VIRUS DEN, LAN'S HP > BLUE RING | A Mettaur falls onto the stage. "It's in your PET. We put it there." |
| `songs` | 1,000 SONGS, then 111 SONGS, KEYITEM > JUKEBOX | Chaud has counted |
| `emblems` | 98 EMBLEMS, PET > NAVI LOG | They do nothing. Yai wants them all |
| `square` | NET SQUARE, LAN'S HP > GATE | Three more MegaMen beam in, each sure to be the one |
| `more` | seven cards | What there is no time for, with fast forward on: always running, A's reach, quitting anywhere, three runs, the chip archive, the Battle Lab, and the jack, which stays |
| `leave`, `thing` | One more thing... | Everybody goes home, and runs back in |
| `capsule` | DATA CAPSULE | It comes down at the picture's top, tells of an Emblem, opens and changes the song. Chaud: it is a box |
| `price` | 9,999 Z, FREE | It is already on everybody's PET. MegaMan would like to be blue again. Later this year |
| `homework` | | Dad has a word for Lan, and the whole hall turns to whoever is holding the console |

What the jokes are at is the kind of show, never BN6, a player or a
maker by name. What Dad says is true each time but for the thousand songs,
which Chaud corrects. Nobody explains a chip or a battle: BN6's own
lessons are its own.

## Its hall

The first draft was a film, drawn for it. The owner called it what it was,
and asked for scenes in the game with stages of their own. So the hall is
a map of BN6's kind with BN6's people on it as its own NPCs, its camera,
its chat box, its songs and its sounds.

The room is set at the moment from pieces of three maps of the player's
own cartridge (`src/map/hall_draw.c`): the Expo pavilion's plates and
platform, the courthouse's carpet, benches and flags, and its entrance
hall's flowers, plants and lamp posts. One map is read at a time and only
the part used is kept, which a PSP's heap needs. The flags have 27 on
them in place of their leaf. Its lights are its colours: the house, the
stage, the spot, the flags' lamps and the pools under the posts each dim
on their own. The screen over the stage is 128 by 56 pixels of the map
itself, so whoever stands before it is before it.

Sixteen people is all BN6 keeps on a map, and all of them have a part: Dad,
MegaMan and the Mettaur on the stage, thirteen in the benches. They are
dressed by BN6's own [sprite command](../rom/scripts-and-shops.md), since
Dad's figure has a colleague's head in it as well, over his own until that
is hidden. The crowd has moods (`src/director/keynote_crowd.c`): it
cheers, dances to the song, starts, looks back at Wily, leaves and
returns, each in their own time and the same way every time. The applause
is noise made as it is heard (`src/audio/applause.c`), not a recording.

## The run meanwhile

Nothing of the run sees it. Before the hall is made the core's state, the
run and the home are kept as the [Battle Lab](battle-lab.md) keeps them
(`lab_battle_keep`), and what the hall writes into the ROM copy is
[kept page by page](../engine/emulation/free-space.md) (`rom_undo.h`). At
the end both are put back. MegaMan stands where he stood, the song goes
on at its bar, and E-Mail is still open on its list if the letter was read
there.

While it is on, the run's own logic rests, nothing is saved, the capsule
and L's counts are away, and the second screen has the PET. A quit in the
middle, a phone's too, first puts the game back and then saves as always,
and so does the soft reset.

## At home afterwards

[Lan's mother](../world/home/mom.md#her-husbands-keynote) sits in the front
row. It is she who tells Dad that it is evening. Before the mail she hears
him rehearse, after the show she calls Lan down to talk about it, and
"homework" turns out to have been her idea. The TV in the living room
[has recorded it](../world/home/town-remembers.md#what-the-tv-recorded),
off the picture the player saw, and plays it while she cooks.

## Changing it

- The words are in `keynote_words.c`, the course in `keynote_script.c`, one
  line a cue. `keynote SCENE` in a test's commands
  ([Playing headless](../devtools/play.md)) starts at a scene of the table, `keynote mail` brings
  the mail.
- The Emblems and the songs are counted as the show is on (`keynote_counted`:
  a `#` in the words). The 98 are the Navi Log's, with the friends'. The
  111 are [the Jukebox's](pet.md#the-jukebox) of all three cartridges. The
  first show had BN6's 37 alone.
- A feature that moves takes its card with it: the screen names the menu
  it is in.
- A new show for a later version needs a note of its own in the profile.
  Today's says seen or not, not which. The same goes for the TV's tape and
  for what his mother has told (`Profile.mom`).

## Checked on 23 December 2026

By scenarios on the host build with BN6's ROM alone
(`tests/scenarios/keynote.py`): NEW GAME from the title to the end of
the show, a run saved before there was a mail, three starts without
watching, a second run, a quit and a soft reset in the hall, a Jukebox
song on the layer, each with the run compared before and after, and with
the other games' ROMs a layer's song of Double Team DS and the letter
closed in the Net Square. The ROM copy's and the RAM's hashes were the same
before and after from Lan's room, from Lan's HP and from a layer
(`CYBERWORLD_EMU_DEBUG`). By eye on whole 240 by 160 frames of every
scene.

The PSP build in PPSSPP continued a run on a layer with all three ROMs,
opened the mail with the capsule's button, played the show to its end at
its pace and went on with the run ([The PSP and the
DS](../engine/emulation/psp-and-ds.md)). With every allocation of the
hall refused on the host, the picture came back, the capsule said why,
and the ROM copy's and the RAM's hashes were the ones from before.

Not on a device yet, and not with a Japanese cartridge.
