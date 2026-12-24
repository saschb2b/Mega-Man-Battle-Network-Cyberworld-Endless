---
type: Feature
title: "The PET"
description: "The PET in a run (`src/director/pet.c`): BN6's screens, Save taking a checkpoint, Options in Comm's place, E-Mail as Dad's lab, KeyItem's profile items and the Jukebox, and the hooks that take them over."
tags: [game, pet]
generated: { by: claude-code/claude-opus-5-6, at: 2026-12-24T21:04:00Z }
---

# The PET

BN6's PET (START on the map) is Lan's own terminal, and so the most
in-world place for what the run knows: what lives in it reads as MegaMan's
and Lan's, not as a game menu (the diegesis matrix: [What MegaMan knows](meta/what-megaman-knows.md), what
MegaMan knows). A run keeps BN6's entries and gives the ones BN6 greys out
a use of its own.

| Entry | In a run |
| --- | --- |
| ChipFolder, MegaMan | BN6's own |
| SubChip | [Heal25%, Heal50%, Heal100%](economy/subchips.md) in order on BN6's screen. The description shows how much HP this use will restore. Heal25% always offers at least 50 HP, limited by the HP missing. Untrap secures the next [Red Data](../world/level-design/red-data.md) in advance. |
| Library | The run's own over the PET: a page per entry (BN6, BN5, BN4) |
| E-Mail | BN6's screen: Dad's mails, the dive and the records first, the Battle Lab's once the lab has sent it ([the Battle Lab](battle-lab.md)), SciLab's [keynote](keynote.md), then the battle data on each guardian met |
| KeyItem | BN6's screen: the profile's own items beside the run's |
| Options (BN6's Comm) | The game's Options over the PET |
| Forms (after MegaMan) | The forms screen: the run's Crosses, five marked for CROSSSELECT, and its Souls |
| Save | Saves the run where MegaMan stands |
| PLACE | The area beside the layer ("JudgeTree 14"), "Deep Net 14" on [the week's dive](../online/weekly-net.md#telling-a-dive-from-a-run) |

## Save

BN6's Save wrote its own save file; a run keeps its own checkpoints
([Running the game's own logic](../engine/emulation/overview.md)). Save closes the PET and takes a checkpoint where
MegaMan stands, as a layer's arrival does, and the PET's own box says
"Run saved." (no face: no character speaks of a save,
[the voice](../voice/rules.md)); the quit prompt then says "Run saved
where you saved it". In the town, before the first layer, there is no run
to save yet, and a note says so.

The box is there for the A that follows. BN6's Save is a screen of its own
(bn6f's `HandleSaveMenu8132B88`) that asks, saves and ends on its words,
which the next A closes. Ours closed to the map with only a small note's
"Run saved", and a playtester's A meant for a save box picked up the
Guardian Data MegaMan faced (session 78). So from the PET's close until
the box is up (the checkpoint waits for MegaMan free to move), A is kept
from the map, for a second at most (`pet.c`, `SAVE_BOX_WAIT`); the box
then takes it. The run's other saves (a layer's start, the arena's door,
the Guardian Data, home) are a line on the [Data Capsule](data-capsule.md)
alone: nobody asked for those.

## Library

BN6's Library lists BN6's chips by BN6's numbers and counts them against
its own 200, with chips no run gives; it has no room for another game's
(its standard tab is a list of 200 and a byte). So the row opens the
run's own Library over the PET, as Options took Comm's (the owner's call,
10 November 2026): BN6's own Library redrawn to the pixel, with pages for BN6,
BN5 and BN4, each that game's own Library in its own order and numbers,
counted against what a run can hand out
([The Library, a page per entry](meta/library.md)). `pet.c`'s hook on the
PET's input takes A on the row (`BN6_PET_ENTRY_LIBRARY`) as on Comm's and
Save's; the game holds under the screen as under the Jukebox, and B or START gives the PET back
with its cursor on Library, as BN6's Library leaves.
The one screen of BN6's the run redraws: its P.A. Memo tab went with it.

## Forms

The menu is ours over BN6's ([The PET's start menu](pet-menu.md)): BN6's
list folded in two columns, Forms after MegaMan. Forms opens the forms
screen over it ([The forms screen](meta/forms-screen.md)): the run's Crosses in
the folder editor's two windows, CROSSSELECT's five and the spares,
swapped with A as the folder editor swaps, and the run's Souls with the
kind of chip each takes. `pet_forms.c` hands the screen what the run holds and takes
back the five, which CROSSSELECT then lists; the game holds under it as
under the Library, and B or START gives the menu back.

## Options

Options is reachable wherever the game is ([The player's guide](../GUIDE.md), Options): the
title's menu has its line, and in a run the PET's menu does, in Comm's
place. BN6's Comm opens the link cable's screens, which a run never had a
use for: it was greyed and buzzed in every run. Its row now reads
**Options**, lit, and A on it opens the game's Options over the PET,
which waits under it, its music held with the game; B closes
Options and the PET is there as it was, its cursor on Options, and the
button that closed it is kept from the game until it is let go, so that
B does not close the PET too.

BN6 has no Options to drive (bn6f searched for config, options and
stereo), and its labels are pictures, so the word is set from the
labels' own letters as the core starts (`src/director/pet_options.c`,
`src/gfx/letters.c`): the p and the i of ChipFolder, the t and the s of
Status (the label BN6 shows in MegaMan's row for another Navi), Comm's o,
MegaMan's n, and Comm's C closed into the O by its mirror image, shaded
as the font shades. They are read from the player's ROM: no picture of
Capcom's is in the source. The word is a column longer than Comm, so the
labels' tiles are copied into the free space with Comm's made Options and
two tiles more after them, and the PET's load list points at the copy
([ROM data](../rom/overview.md), the PET menu's labels).

## Letters from friends

Mayl's **The ducks!** comes with the first visit home after a guardian
and keeps the meeting place for the group.
Dex writes **Come early?** to Lan separately. It comes after
[GutsMan's quiet request](netcafe.md#dex-writes-to-lan).
Reading it clears NEW. The original letter stays in E-Mail after
Lan answers in class 6-1. Going straight to school works too.
Dad then sends **Rescue duty**. He’s asked Dex and GutsMan to escort
lost Navis back up the Net. The [practice battle](last-one-back.md#take-a-side)
is available even if Lan leaves Dad’s letter unread. The week's net has
none of the three.

## E-Mail: Dad's lab

Dad's lab watches the dive, and two mails from him head the list, made
again on each layer, read and never marked NEW:

- **Dive report**: the layer (of the short net's ten), the act and the
  area; the guardian ahead as MegaMan knows him (his name from battle
  data, word on the net, or "a strong Navi. We don't know who yet");
  ScrtData; the folder, the Cross and its weakness, the threat and the
  helpers brought.
- **Records**: every guardian met in any run with MegaMan's wins and
  losses, three a page, "code" beside those whose NaviCode he holds; how
  many of the seventeen he has met, the best layer and the Nest's wins.
- **Compression**, from the first compression code entered in any run:
  Dad compresses these programs before every dive ("Lan,I compress these
  for MegaMan before every dive."), then each code entered, a line each,
  the program as the NaviCust lists it and its ten buttons five and five
  ("Custom1  LBBRB AALRR"); not how to enter one, BN6's own, which the
  player has just done, nor that entered again it undoes itself; NEW with
  each new code ([The meta layer](meta/overview.md)).
- **Endless Net** (from NetBBS): netizens' threads about the net, more as
  the profile goes deeper, NEW with each new post ([Rumors](meta/rumors.md)).
- **The new PET** (from SciLab), once a first run is over: [their keynote](keynote.md),
  which shows what this game adds to the PET. It plays as the letter is
  closed, any number of times, and is NEW until it has been seen.
- **Colors**, from the first palette past Classic, NEW once: where MegaMan
  changes his colours and that AsterLand sells some
  ([MegaMan's palettes, earned](looks-earning.md)).

They were once a screen of the engine's own behind Comm (the SciLab
link), drawn over the PET: it held the game still, its music with it, and
looked like none of BN6's screens. As mail they are BN6's own screen, its
music playing on, and Comm is BN6's again.

For every guardian MegaMan has battled, in any run, the PET holds a mail
from Dad, its subject the guardian: "Lan, I sorted out MegaMan's battle
data on HeatMan's copy. Here it is, as he logged it", then the guardian's
warning in MegaMan's words and face (the briefing's, [The meta layer](meta/overview.md)). What
the layer's briefing said once can be read again any time. A run's mail
lives in the game's memory: a new run is given every guardian's at its
first layer, without a word; a guardian battled for the first time mails
his on the next layer, and MegaMan says so ("Mail from Dad, Lan!").

On a second screen (the 3DS's bottom one, an Android handheld's second
display) the mail under the cursor, or open, shows by its sender as BN5
DS reads a mail: Dad's face and name, the BBS by its name alone, with
the subject and how many of the list's mails are new (issue #83).

## KeyItem: what the profile holds

BN6's list shows the run's items (ScrtData, with a description of our own:
three open the golden gate) and five of the profile's, in the ids
`0x47`-`0x4F` BN6 leaves nameless:

| Item | Shown | Says |
| --- | --- | --- |
| NaviCode | once a guardian has been deleted twice (the Navi gates' code, [The meta layer](meta/overview.md)) | whose codes MegaMan holds, two by name, and that each opens its gate |
| DarkPass | once the Secret Area has been cleared in any run | that the dark way to the Undernet is open |
| LibCard | always | how many chips the Library holds, and at how many a vault on this layer opens |
| Jukebox | always | that A opens the songs found in Mystery Data, and that one left on plays on the run |
| LabPass | once the Battle Lab is there ([the Battle Lab](battle-lab.md)) | that it is the lab's pass, and on how many virus families the battle data is complete |
| BtlrCard | once the first Virus Battler has given it ([The Virus Battler](../world/level-design/virus-battler.md)) | BN6's own words; A opens BN6's own VIRUS LIST of the card: the families on it, their V1's data and descriptions |

The BtlrCard (`0x40`) is BN6's own key item, and its screen BN6's: the
card's flags, the profile's (`src/director/btlr_card.c`), are set in the
run's game as MegaMan comes onto each layer, and the item with them.

The profile's items are given on each new layer and at home wherever
the game's state lacks them (`pet_text_items`). Older checkpoints can
still carry the former Square key item at `0x4A`. Clear it on load and
leave the following IDs in place.

The Spins show with BN6's own words, those the profile has found in the
net, one a run ([The meta layer](meta/overview.md)): each lets a held NaviCust program of its
colour turn with L and R. The descriptions that count are made again on
each layer.

### The KeyItem cursor


BN6 itself opens a screen from A on a key item (bn6f's `sub_8128BF0`,
for key item `0x40`), so a key item that opens one is BN6's own way. The
engine reads the KeyItem screen's cursor to know which item A was
pressed on (`pet_key_item` in `pet.c`, no hook): the PET screen's state
at `0x02009A30` while it takes input (+0x01 and +0x02 both 4), +0x0D the
column, +0x20 the row, +0x24 the scroll, and the list of held items at
`0x0201BF00`, two bytes an entry, the entry under the cursor at
(scroll + row) * 2 + column ([ROM data](../rom/overview.md), the KeyItem
screen's cursor).

In the Net Square the PET opens as everywhere. Its changes come home
onto the gate's checkpoint ([The PET in the Square](../online/square/pet.md)).
Save explains that the run was saved at the gate.

### The Jukebox

The Jukebox (`0x4B`) starts with an empty album. The first green, blue or purple
Mystery Data taken on a layer adds a recording alongside the normal
reward. The field shows its title and cartridge once the box closes.
The [profile](../engine/saves.md) keeps it immediately. The 111 recordings
include 37 songs from BN6, 40 from BN5 and 34 from BN4. The last five
BN5 Battles rows are [Double Team DS's alternate battle themes](../rom/bn5-ds.md#battle-themes-and-sound-effects).
Existing recordings retain their cartridge and song numbers.
A [weekly dive](../online/weekly-net.md) writes only
to the week's profile, as it does for other finds.

`den_music_frame` observes a rise in the number taken. The first
observation establishes a baseline so a checkpoint cannot collect a
find by loading it. `album_find` remembers the layer seed against the
cartridge and song number. It picks among missing songs with a private
roll and skips a seed already collected, even on a different set of ROMs.
With Mettaur home and an empty collection, the first song is Green Town.
This leaves the layer generator, its rewards and the run's RNG alone.
The [Virus Den's cabinet](virus-partner.md#by-the-trees) plays these same
recordings for the residents. The Battle Lab keeps its choice of backing
music.

A on it opens a PET screen over the
KeyItem screen in the look of Trade Central (our own
drawing: BN6 has no screen of the kind). Under it the game holds still,
its core's frames not run (`pet_holds` in `scene_emu.c`), so its music
stops with it and goes on where it was once the Jukebox closes; the
songs play on the PET's own player (`src/jukebox/pet_player.c`). BN6's and
BN4's are on the engine's MP2K, BN6's code ([The engine's own sound](../engine/emulation/engine-sound.md),
The PET's player), and BN5's on [the DS's own sound driver](../multirom/music.md#the-dss-own-sound).

The owner chose music only for the PET and Den. With no recordings the
PET stays on the Mystery Data hint. With the full album, turning right
from BN5 Screens goes straight to BN4 Towns. A former sound-test
selection in `jukebox.ini` is ignored. The play mode still applies.
The [DS clip check](../rom/bn5-ds.md#the-ds-sound-test) stays in the
developer's cartridge report.

Only collected songs appear in the album. Each cartridge has Towns (real-world
places), The Net (areas and comps), Battles, Story and Screens.
Empty sections disappear. The list filters the table in place.
New songs go at the end so existing entries keep their order. The Den matches guest
songs to residents by cartridge and number independently of the section.
A unit test (`tests/test_core.c`, test_jukebox_songs)
holds the list to each game's music player: every song of each range
once, the ones left out each with its reason, and a game for each ROM the
engine reads, so the next ROM's songs cannot be left out. The left panel shows the collection by cartridge until a song plays.
Then it shows the song's name, game, number, elapsed time, loops and a
meter for each of its tracks, eight at most: a DS song with more shares them. The current mode and START share
a panel below it. The right window holds the section's songs.

| Key | Does |
| --- | --- |
| Up, Down | the cursor |
| L, R (Left, Right) | the section before or after, the cursor on the song playing where it is in it |
| A | plays the song under the cursor. On the one playing, whose note turns into a stop's square there, it stops |
| START (SELECT) | the play mode: **Repeat** (the song over and over), **In order** (the section in its order), **Shuffle** (the section in any order) |
| B | closes it, the song left on: [a run's layers play it](#the-song-on-a-run) |

A tap does each: a song's row plays or stops it, the section's arrows turn it, the
panel below the player changes mode. In order and
Shuffle, a song that loops plays its loop twice, then fades over two
and a half seconds; a song that ends (the jingles) ends, BN6's holding a
minute of rests before their end, which three seconds of silence after
it has sounded counts as its end. Then the next, after three quarters of
a second. The data folder's `jukebox.ini` keeps the row the Jukebox was
left at (`song`), the song left on (`run`, no line once it is stopped),
each by its cartridge and number, and the play mode (`mode`). It opens
on the song left on, playing, or quiet on its row, where this profile
has the song and its ROM is present. A weekly dive has an album of its
own and so a file of its own (`weekly-jukebox.ini`): what is played there
leaves the personal runs' song alone.

**The names** are ours, for where each song plays (`jukebox_text.c`):

- *Verified in the ROM:* a song a map plays from BN6's map-music lists
  (`0x080360E4`, read by `playCertainMapMusicBasedOnEventByte`; every
  chapter's list read, [The real world and home](../rom/world.md), Real-world music): Central Town
  0x03 (group 0x01's first map), Indoors 0x04 (Lan's house, Aster Land),
  Cyber Academy 0x05, Seaside Town 0x06 (group 0x03), Green Town 0x08
  (group 0x04), Sky Town 0x07 (group 0x05's first map), ACDC Town 0x24
  (group 0x00's first map), The Net 0x13 (every area's maps), Robot
  Control 0x10 (group 0x80), Aquarium Comp 0x11 (0x81), Judge Tree Comp
  0x12 (0x82), Mr.Weather Comp 0x0A (0x83), Graveyard 0x09 (0x96),
  Undernet 0x14 (0x95), and in the last chapters' lists Pavilion Comp
  0x20 (0x85), The Expo 0x25 and Pavilion 0x18 (the Expo's site, 0x06, in
  chapter 0x61 and in 0x60 and 0x62) and Cybeasts 0x21 (the net in
  chapters 0x21 and 0x54); the battles' songs from their BattleSettings
  (Virus Busting 0x15, Boss Battle 0x16); songs started by code with
  their number as an immediate (`movs r0,#n` before a `bl` to
  PlayMusic, `0x080005D4`): the title 0x01, Game Over 0x1B (the game
  over screen's), Credits 0x1D (the staff roll's), NaviCust 0x1E.
  Verified where they play, their names bn6f's: Something's Up 0x0B and
  Crisis 0x0C (the towns' maps in some chapters), Transmission 0x0F (one
  call, the jack-in's, a song that ends) and Defeat 0x1A (four calls in the battle's
  code). BN5's ([BN5's maps, songs, text and objects](../rom/bn5-world.md), Where BN5 plays its songs), each
  where its game starts it: its map-music lists (`0x080361C8`, one a
  chapter) for ACDC
  Town 0x03, Indoors 0x04 (ACDC Town's houses), SciLab 0x05 (group
  0x01's five maps, and Higsby's, 0x00:7: its lab, lobby and
  control room, seen in romlab), Beach Day 0x06 (Oran Isle's shore),
  Oran Isle Mine 0x0B (the ten maps of its mine), Queen Bohemia 0x07 (the
  ship, group 0x03), End City 0x08 (0x04), Nebula Base 0x09 (0x05), Main
  Comp 0x10, Drill Comp 0x11 (0x81), Ship Comp 0x20 (0x82), Gargoyle Comp
  0x21 (0x83), Factory Comp 0x12 (0x84), The Net 0x13, Undernet 0x14;
  its battles' records for 0x15, 0x16 and Final Battle 0x17 (its last
  story records, its final boss's); the same calls as BN6's, at the same
  routines moved, for 0x01, 0x0F, 0x1A, 0x1B, 0x1D and 0x1E, and its
  battle's win for Victory 0x19 and Fanfare 0x1F (by the battle's
  options, as BN6's). Its scripts' music commands, every script of every
  map walked (its cutscenes', its objects' and its text archives'), for
  the rest: Nebula 0x02 (Regal's and Nebula's scenes), Crisis 0x0C
  (an attack, a cave-in, Nebula on the move, and each town in the chapters
  it is in trouble), Sorrow 0x0D (MegaMan
  taken), Hope 0x0E (the friends' Navis come to help, ProtoMan and
  Colonel hear MegaMan's voice, the last rally), Beach Day again (the
  swimming race and the fishing), Oran Isle Mine again (a fast Navi who
  slipped past MagnetMan shows himself), Challenge 0x23 (the
  fishing contest's big catch, a battle against a hundred foes, and the
  link's name entry and battle menu), Before the Boss 0x1C (ProtoMan or
  Colonel showing himself, the scenario comps' last maps, a mission's
  opening). Its Liberation Missions' (heard in romlab on mission 1, the
  BGM's player, 31 at `0x02011470`, its song header read against the
  song table `0x08155BF4`): Liberation 0x22, the board's own through
  both phases (its clock running on from one to the next); Area
  Liberated 0x18 as the mission is won and the Colonel tallies its
  phases (the board's routine 6); One-Turn Win 0x24, where a
  liberation's battle is won in its first turn, in place of the win's
  usual song. BN4's ([BN4 Red Sun's tables](../rom/bn4.md), Where BN4
  plays its songs; `tools/bn4_songs.py`), each where its game starts it,
  its map groups seen in romlab: its map-music lists (`0x0802AFD0`, one
  a chapter) for
  ACDC Town 0x02 (group 0x00's streets), Indoors 0x03 (its houses),
  0x04 (group 0x01's street of shops), 0x05 (group 0x02, the tournament's
  stadium), Castillo 0x06 (group 0x03), Netopia 0x07 (the countries,
  0x04), Space Center 0x08 (group 0x05: a control
  room over space and its tower), The Net 0x12 (the net's areas and
  comps), ElecTower Comp 0x0F (group 0x80's two rusted maps), ToyRobo Comp
  0x10 and Dracky Comp 0x20 (group 0x81's first three maps and its
  fourth), Meteor Comp 0x11 (0x82), Undernet 0x13
  (the Undernet and Black Earth), and Emergency 0x0B (the towns
  as trouble strikes); its battles' records for
  Tutorial 0x21 (the first lessons' Mettaurs), Virus Busting 0x14, Boss
  Battle 0x15 (the Navis), Tournament Bout 0x17 (the tournaments'
  opponents) and Final Battle 0x16 (Duo); its code for Title 0x00 (the
  title's start), Jack In 0x0E (the jack-in's tunnel, main mode 0x0C),
  NaviCust 0x1D (its screen's opening), Game Over 0x1A, Credits 0x1C (the
  staff roll), Defeat 0x19 (a battle lost), Victory 0x18 and Fanfare 0x1E
  (a battle's win, by its options, as BN6's and BN5's), Champion 0x1F (the
  Free Tournament won, and the tournaments' stages) and Tournament 0x09
  (the bracket's start, the link's Operation Battle menu, and the
  matches announced in its scenes). Its scripts' music commands, every
  script of every map walked, for the rest: Nebula 0x01 (the syndicate
  shows itself), Something's Up 0x0A (a dark chip explained, a shop
  threatened, a curse spoken of), Emergency 0x0B (attacks, kidnappings,
  fires and hostages), Sorrow 0x0C (farewells), Hope 0x0D (friends calling
  MegaMan on, a foe turned), Before the Boss
  0x1B (Nebula's Navis showing themselves before a fight). *Assumed:* the
  two place names, ElecTown 0x04 (the shops) and Den Dome
  0x05 (the stadium as its scenes name it), the places themselves seen.
- *Assumed from bn6f's names* (`constants/enums/SoundOffsets.inc`, the
  community disassembly's, read as leads, never copied as a list) where
  no map list or code reached them: Before the Boss 0x1C (the boss
  prelude the run's guardians play), Crossover 0x22, Final Battle 0x17,
  Shark Chase 0x23, Villains 0x02, Sorrow 0x0D, Good Times 0x0E, Victory
  0x19, Fanfare 0x1F: BN6's alone now, BN5's each named for its own
  place above.
- *The places' names* of BN5's ship, castle town, base and comps and of
  BN4's ToyRobo, Meteor and Dracky come from
  [the community music lists](../research/sources.md#the-jukeboxs-songs), by
  song number. The games' own map lists put each song on those maps, and
  Double Team DS's sound archive names BN5's the same way.

**In a run**, three of BN5's songs play where BN5 plays them
([BN5's music in a run](../multirom/music.md)): Before the Boss as a guardian
logs in on BN5's areas, Area Liberated as a dark layer is won, One-Turn
Win at a liberation's battle won in its first turn.

**In the café**, seven of these songs belong to the
[small games](netcafe.md#music-and-wipes), each picked by the place it
plays in its own game. They need no recording and add none.

### The song on a run

A song left on as the Jukebox closes goes on over KeyItem and the PET,
then on the map, on every layer after it and on the next dives, until it
is stopped or another takes its place, in the Jukebox or on the
[Data Capsule](data-capsule.md) (`src/director/run_music.c`). The owner's ask of 22 December 2026, from
a player's idea in discussion #1355: the run's layers alone, under the
fades and cuts their own music has. Home keeps the songs chosen for it.
There is no table of songs to areas and no setting: one player with one
song on, where the songs already are.

| Where | Plays |
| --- | --- |
| A layer's map, a dark layer's board, an arena before its guardian speaks and once he is beaten | the song left on |
| A battle and its win, a guardian's prelude and fight, a dark layer's cues, the NaviCust | the game's own. The song waits, then goes on from there and is back at its level in 24 frames |
| A [Crosstalk layer](crosstalk.md) and [the golden gate's](bosses/super-bosses.md#bass-at-the-golden-gate) | their own: the radio and Bass's theme are what these layers are |
| Lan's home and the towns, the Virus Den, the NetCafe, the Net Square | their own |

**Why these.** Music tells the player where he is and what is at stake
([BN5's music in a run](../multirom/music.md), Why these). A fight, a
guardian and a mission's end each say something with their song, so they
keep it. A layer's own song says the area, which its floor, its
background and its name say too. That is the one part a player can take
over without losing a cue.

**It goes where the layer's song goes.** The game's music player runs on
under it, unheard for that one song, and the engine reads it after each
frame of the game: the song fades as the game fades the layer's on the
walk to a guardian, stops where it stops and drags where a
[Glitch layer](glitch-layer.md) drags it. Fast forward leaves it at its
own pace. Options, the Library, a reward pick and the other screens of
ours over a layer keep it going. With Options' music off it is silent on
the run, as the layer's would be, while the Jukebox still plays what it
is asked for. In order and Shuffle go on from song to song as in the
Jukebox. How it is heard and silenced: [The core's sound](../engine/emulation/core-sound.md)
and [The engine's own sound](../engine/emulation/engine-sound.md).

**The [Data Capsule](data-capsule.md)** at the picture's top centre names
it once MegaMan can walk on a layer, and again as another song comes on.
Then a note and a level meter of 28 pixels stay up while it plays, and its
button or a tap opens the player: the song before and after, Play and
Stop, the mode, and the way to the whole list. A song left on at home
shows NEXT RUN before its name, since nothing of it is heard there. The
first version of the day went after 170 frames, so as not to cover the way
north for good. The owner asked for the small one to stay.

**Checked** on 22 December 2026 with the sound dumped
(`CYBERWORLD_AUDIO_DUMP`, `CYBERWORLD_AUDIO_OFFLINE`): the Jukebox at
home is sample for sample the build's before over 1,810 frames. On an
act of seed 15 with and without a song on, the fade before the guardian,
his prelude and the game's music after are the same samples, and the
layers' own songs leave nothing in the song's place. Fast forward at 3x
leaves the song matching its own render (`--render-song`, correlation
1.00), and a Glitch layer does too until its drag begins. `tests/scenarios/home_pet.py` holds the rest
(`jukebox-run-song`, `-act`, `-kept-out`, `jukebox-on-a-layer`) and
`tests/scenarios/capsule.py` the player's part, read from the state's
`runmusic`, `capsule` and `juketime` lines
([The agents' tools](../devtools/agents-tools.md)).

## How the entries are taken over

The key items' names and descriptions and the mails' senders, subjects
and bodies are BN6's text archives rebuilt from the player's ROM on the
core's copy, our scripts in place of some, in the free space
([Running the game's own logic](../engine/emulation/overview.md)), and the literals the screens read them through
pointed at them ([The PET and the second screen](../rom/pet-and-second-screen.md), the PET).

Flag `0x1706` (`EVENT_PET_COMM_SAVE_DISABLED`), which a run keeps set,
greys Comm and Save and makes A on them buzz. On the core's ROM copy
(`pet.c`, [ROM data](../rom/overview.md)) a hook runs as the PET's input handler
begins: A on Save or on Options (Comm's row) is taken from the game and
written to the menu's spare byte (`0x0200DF2F`), which the engine reads
each frame; and the grey's stores to Save's and Comm's colours are
no-ops, so both show lit. BN6's own Save and Comm never run. Where the
player's ROM does not hold the labels as read, Comm stays as BN6 has it,
greyed, and A on it buzzes.
