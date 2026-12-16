---
name: trailer
description: Make Cyberworld Endless's trailer for a release on the series' blueprint - the house look and band (the homepage frame in tools/trailers/pet.py, the slots and band in house.py and house_music.py), Dad as the narrator in BN6's own chat box, and the release's own half (its accent, field, cut, tune, segments and shots), footage from scripted runs, built in tools/trailers/, reviewed frame by frame and by numbers, its YouTube thumbnails drawn, then shown everywhere the project shows its face (the site's hero, every page's preview, the README, the notes, the 3DS banner's sound). Use when asked for a trailer, a release video or a new cut, when a minor release (0.N.0) is being prepared, or when the trailer's music, look, narrator, blueprint or placement is to change.
---

# The trailer

A release that changes how the game looks or plays gets a trailer of its
own, and it replaces the last one everywhere (AGENTS.md, Trailers). The
project's face changes with the game instead of piling up. Read
`blueprint.md` first, then `lessons.md` (the trailers made so far and
what the owner said of each) and `music_rules.md` before writing a note.

**From 0.22.0 every trailer is made on the blueprint** (`blueprint.md`;
the owner, 15 November 2026: "stable trailers. like a blueprint. So that
not every trailer looks completetly different. Yet has as much freedom to
showcase its changes"). The series' half is fixed in code: the slots, the
frame, the narrator, the band (0.17.0's, the trailer he named as the
reference for its music and its pace). The release's half is the cut: its
name, accent, field, cut, tune, segments, shots and Dad's lines. Where
this file and `blueprint.md` differ, the blueprint holds.

Before it (13 October 2026) the rule was "never the last trailer with new
screens", a look and a piece of its own each time; what is left of that
rule is the release's half: never the last trailer's shots, tune, accent
or motif again.

## The owner's gates

A cut that misses one of these is not shown to the owner as a candidate.
They hold above any time box: a trailer that cannot pass them in its
time waits, it is not cut short. Each came from a cut the owner refused.

1. **The look is the game's world, in the project's style.** Build it
   from Battle Network's own visual language as the project already shows
   it: BN6's PET look (the band, cyan-framed windows on a navy field, the
   INFORMATION box, the orange cursor arrow, the green pill; `docs/engine/ui.md`,
   `src/gfx/pet_look.c`, the site's frames in `tools/site_art.py`'s
   colours), the net's grids, a battle's or a board's own screens.
   Never a real-world metaphor dressed over the footage. 0.16.0's first cut
   dealt shots as cards onto a casino's green felt under a lamp; the
   owner: "it is totally not in our design style."
2. **The music grows from one chosen Battle Network song, and sounds like
   it.** The owner's measure (26 October 2026): music that would make
   Akari Kaida proud. She wrote songs for Battle Network 1 and 5 (her own
   2008 interview) and is one of the series' main composers, beside
   Yoshino Aoki and Toshihiko Horiyama; BN5's songs, hers among them, are
   in reach in its ROM. Pick the song from the ROM for what the release is about (the
   feature's own theme first), read its habits (step 2), and keep its
   tempo, groove, harmonic language and the roles of its parts audible,
   so that a fan hears where it comes from (never its notes). Numbers that
   match are not enough: 0.16.0's first piece read "busier than the
   source: none" and still sounded "rather random" to the owner.
3. **Every melodic part on the soundfont, always.** The lead, the
   backing and the bass play FluidR3 GM's instruments (`sf.instrument`
   through `SOUNDFONT`: `tools/trailer_soundfont.py`, rendered by
   `render_any` in `docker/Dockerfile.music`'s image), named by role in
   the piece's `SAMPLED_PARTS` (`{'lead': ('sflead',), 'backing':
   ('mallet',), 'bass': ('sfbass',)}`), and so do its chords and drums.
   The GBA's squares never carry a part alone, but they **double the lead
   and the backing** at the source's duty, under the samples: MP2K mixes
   samples at 13379 Hz, so nothing sampled sounds above about 5 kHz, and
   a GBA's top comes from its squares and its noise channel's hats. Pick
   bright, light programs (a xylophone or celesta, a picked bass) over
   dark ones (a marimba, a fat synth bass), and give the source's busiest
   sampled track a counter-part of its own (short notes, a bright voice a
   section, moving across the stereo). `music_check.py` fails (exit 1) a
   piece or a sketch where fewer than four in five of a part's notes are
   the soundfont's (a square doubling a sampled note counts with it), and
   prints its highs above 3 kHz at the full band beside the recording's:
   the two within a point, or it is dull. Nothing that fails is rendered
   for the owner or cut into a trailer. 0.16.0's first piece and 0.19.0's
   first cut played their melody, backing and bass on the squares and the
   wave with a few sampled accents, and the owner heard no soundfont
   (2 November 2026: "make sure the trailer skill forces you to always use
   the soundfont. otherwise it is just not on the quality we want"); the
   fix that put them on the soundfont alone kept a quarter of the
   recording's highs and missed its busy sampled track, and the owner
   heard it "dull" ("it sounds much lighter and more complex").
4. **Sketches for the owner's ear before the piece, always** (step 2's
   sketch step): two or three eight-bar sketches from the chosen song, in
   the soundfont, rendered to `.build/trailer-sketches/`, sent to the
   owner; he chooses one, and only then is it grown into the piece. Never
   skipped for time (0.16.0's first piece skipped them).
5. **The owner sees the cut before the tag.** The render goes to him; the
   release waits for his word. A green `music_check.py`, sheets that look
   right and tests that pass are the agent's own checks, never his
   approval.

## The structure (every trailer)

(`blueprint.md`, The slots, is this structure as it now stands: the
narrator's hello after the title card, his thanks before the stinger,
the homepage's note from Saschb2b across the stinger and end card,
the bars each slot takes, 45 to 75 seconds. What follows is where it came
from and its label grammar, which the house frame keeps.)

The owner (26 October 2026): "I want structure, and professional polish,
while still making each trailer unique and interesting to consume",
pointing at two update trailers to study frame by frame: Cyberpunk 2077's
Edgerunners II update overview and The Blood of Dawnwalker's Update 1.1.
Both run on the same skeleton, so every cut here does too. The skeleton
is fixed; what fills each slot (the look, the transitions, the music, the
moment chosen) is the trailer's own.

| Slot | Length | What it holds |
| --- | --- | --- |
| 1. Cold open | 2 bars | One or two of the release's most striking moments, full frame, no words. The music's intro. |
| 2. Title card | 2 bars | Cyberworld Endless, the release's name and its version, and that it is out now ("0.16.0 · OUT NOW"), held still long enough to read. |
| 3. Feature segments | 3-5 bars each | One segment for each headline of the CHANGELOG, most important first, two to four segments. A segment opens on a one-bar section card (the feature's name, its colour), then two to four shots of a bar each, each showing one concrete thing the feature does. |
| 4. The rest | 1-2 bars | Everything else in the CHANGELOG as one recap grid: a tile each, a short label and a picture, and a count where there is one. Dawnwalker's "1100+ other fixes and improvements" is the model. |
| 5. Logo stinger | 1 bar | The logo with the version, on the music's last cadence. |
| 6. End card | 2-3 bars, held | Logo, "0.16.0 · out now", where to play it (the systems by name or our own drawn icons), the site's address, and the ROM line (your own BN6 ROM; unofficial, not affiliated with Capcom). Still, readable, the cut's last frame. |

The labels hold one grammar through the whole cut:
- **The chapter heading** gets one bar beside a live take. Clear the
  heading when play moves to 4x. Leave the sides free of menus and gauges.
- **The feature caption** is one line in one fixed band, concrete and
  where possible counted ("5 BATTLERS, 33 ROUNDS", Cyberpunk's "40+ NEW
  VARIANTS OF CYBERWARE"), at most about 40 characters. Leave it empty
  for a sequence that reads on its own.
- **Never two words change at once.** A caption stays at least 1.5
  seconds (about three words a second), its change on a beat.
- **One type family and one place for each kind of word.** Nothing moves
  between shots but the words themselves.
- **Inside the safe area** (5% of each edge), at 1280x720: captions at
  least 28 px tall, labels 18 px.
- **The game picture as large as the look allows.** The shots are what
  sells; the frame serves them.

A cut is 35 to 60 seconds: as many bars as the slots need, the piece
written to that length (its `BARS`). The unique part of each trailer
lives in the slots, never in moving them: a cut that opens on a title,
drops the end card or lets a caption wander is not shown to the owner
as a candidate.

## The parts

| Part | Where |
| --- | --- |
| The blueprint's fixed half: the house look (the frame, the slots' pictures, `Trailer`, `Segment`, `Shot`, `Tile`, `Narration`) and the house band (`form`, `arrangement`, `sketch`) | `tools/trailers/pet.py`, `tools/trailers/house.py`, `tools/trailers/house_music.py` |
| A cut: footage, look, `VERSION`, `POSTER`, `PLAY_LABEL`, `scenes()`, `compose(only)`; on the blueprint a `pet.Trailer` with `PLAY_POSTER = T.play_poster` and the release's half, with `THUMBNAILS` and `YOUTUBE_HOOK` for YouTube | `tools/trailers/vX_Y_Z.py` |
| Its footage's runs: `SCENES`, and `MARKS`, what each sample shows | `tools/trailers/vX_Y_Z_footage.py` |
| The narrator's talk: Dad saying `CYBERWORLD_NARRATE`'s boxes in BN6's own chat box | `--talk narrate:FRAME` (`src/director/director_dev.c`) |
| Its YouTube thumbnails, an SVG each drawn by Chrome | `tools/trailer_thumbnail.py`; the youtube-publish skill's `thumbnail.md` |
| Its music: `arrangement()`, `instruments()`, `BPM`, `BARS`, `TAIL`, `MIX`, `DS_ENV`, `DS_GAIN`, `DS_LEVEL`, `REVERB`, `BANNER`, and optionally `HARDWARE`, `CHORD_SAMPLES`, `SOUNDFONT` and `BANNER_AUDIO` | `tools/trailers/vX_Y_Z_music.py` (standard library only: the 3DS build renders its banner, or copies its kept `BANNER_AUDIO`) |
| Which is current | `CURRENT` and `VERSIONS` in `tools/trailers/__init__.py` |
| The shared kit: capture, `from_shots`, `from_clips`, `shot`, encode, the play poster | `tools/trailer.py` |
| Online footage: a local server and several headless games at once in its Square, each with its data folder, name and script | `tools/trailer_online.py` (a cut's `online_scenes()` and `footage(keep)`) |
| The Game Boy Advance's sound: squares, wave, noise, Direct Sound, MP2K's echo; a sampled kit of our own in the manner of BN6's (clipped drums, chord samples, a distorted stab, pitch bends) | `tools/trailer_music.py` |
| Sampled instruments from a soundfont (FluidR3 GM, MIT), cut into MP2K samples; the image that holds it, where such a piece renders (`render_any`), and its 3DS banner kept as our own audio (`BANNER_AUDIO`, `--write-banner`) | `tools/trailer_soundfont.py`, `docker/Dockerfile.music`, `3ds/banner-VERSION.wav` |
| What makes a Battle Network theme, as rules with their numbers; why 0.13.0's piece read as generic | `music_rules.md` |
| Sketches for the owner's ear before a piece (not cuts) | `tools/trailers/sketch_*.py` |
| Helpers for this skill | `scripts/song_habits.py`, `scripts/music_check.py`, `scripts/sheets.py` |

`python3 tools/trailer.py [VERSION] [--keep] [--footage] [--frames A,B]`
captures, renders the music, draws and encodes; only the current one
(`trailers.CURRENT`) writes `docs/clips/trailer.*`. Any other renders
into `.build/trailer-VERSION/out`: the earlier cuts, whose videos stay at
their release's tag, and the next release's while it is made (it is in
`VERSIONS` from the start and becomes `CURRENT` at step 6).

## 1. The brief (before any code)

Write down, in a few lines:
- **The release's headline**, from the CHANGELOG section: what a player
  would tell a friend. The trailer shows that, not the whole game.
- **The release's half** (`blueprint.md`, The frame): its accent, its
  field's motif, its cut, each from what the release is about (0.22.0's
  saves: the RUN! button's green, packets climbing the net, a shot drawn
  in as a transfer fills). Name what the last trailer chose
  (`lessons.md`) and choose others.
- **Dad's lines** and what plays behind each box (`blueprint.md`, The
  narrator).
- **The arc in bars**, on the structure's slots (above): which moment is
  the cold open, the title card's words, each feature segment's section
  card and its shots in order, the recap grid's tiles, the stinger and
  the end card, each with its bars. The music's sections fall on the
  slots: its intro under the cold open, its hook arriving with the title
  card, a lift into each segment, its cadence on the stinger. 35 to 60
  seconds.
- **The seed song** (the owner's gate 2): two or three candidates from
  the ROMs, the feature's own theme first (0.16.0's Virus Battler plays
  BN6's 0x15), each with a line on why it fits the release; the sketches
  come from them and the owner's ear picks one.
- **The look's sources** (gate 1): which of the game's own screens or the
  site's PET pieces the look is built from, and how it differs from the
  last trailer's devices.
- **The claims**: every headline and caption checked against the CHANGELOG
  and docs (0.12.0: "one battle in four from the second act", "six
  areas", the Dark Soul rising after a missed Chaos Unison). A trailer
  that oversells is a bug report waiting.

If the owner gave a reference (a recording, a video), the vibe follows it;
ask only when the release's headline leaves the vibe open.

## 2. The music

Original, always: the habits of a source song, never its melody, chords in
its order, or samples. The repository must never hold Capcom's sound; a
recording the owner hands over stays in `.build/`.

Read `music_rules.md` first, its Discipline above all. 0.13.0's piece was written from "Surge of
Power!"'s habits and still read as "AI-ish" to the owner: the habits had
become a wall of held notes in clean tones, one rhythm cell in every bar,
nothing between 120 and 500 Hz. The rules there say, with the numbers
behind them, what a Battle Network song does instead: harmony, melody,
the squares' jobs, bass, drums, arrangement, mix and timbre.

1. **Read the source song's habits** from the ROM:
   `python3 .claude/skills/trailer/scripts/song_habits.py bn5 0x01 --bars
   --detail --theory` gives the tempo, each track's role (voice kind,
   envelope, duty, sample size and loop, note lengths, range), how it is
   played (velocity levels, the gate of its notes, pans, bends,
   vibrato), the drum kit's keys and what each one is (a sample or the
   noise channel), the key's pitch classes, the harmony and melody in
   aggregates (the chords as degrees and qualities, the roots' moves, the
   harmonic rhythm, each part's intervals and repetition), the drums'
   places and notes a bar per track (the form). A song on a pickup counts
   its bars late: the script guesses the bar line (`--offset N`); rerun
   with it before reading the drums.
2. **Read the recording** if there is one: `scripts/music_check.py
   --ref FILE` prints its balance and its punch (the swing inside a beat)
   to match.
3. **Sketch first, never skipped** (the owner's gate 4). On the
   blueprint the sketches are three tunes on the house band, nine bars
   each (`house_music.sketch(TUNE)`, `sketch_house_a.py`; `blueprint.md`,
   The music), and steps 1, 4 and 6 are the band's, done once. Off it
   (the owner's word): before the full
   piece, write three eight-bar sketches (12-16 seconds) from the chosen
   song, in the soundfont (gate 3), in different moods as modules beside the cuts
   (`tools/trailers/sketch_a.py`; not in `VERSIONS`), render them with
   `python3 tools/trailer_music.py OUT.wav --piece sketch_a` to
   `.build/trailer-sketches/` as WAV and MP3 (ffmpeg in its image), and let
   the owner choose by ear (owner, 22 October 2026). The chosen one grows
   into the piece. Every sketch passes step 7's checks before the owner
   hears it, its parts moving as the source's do: the owner hears the
   difference (0.15.0's first sketch A, "all over the place").
4. **Write the habits down** as the piece's docstring, as
   `v0_3_0_music.py`, `v0_12_0_music.py` and the sketches do: tempo, key
   and mode, each channel's job, the kit's pattern, the form, then what
   this piece does with them. That docstring is the proof the piece is in
   the manner of the source and not a copy.
5. **Pick a tempo whose bar is whole video frames** at 30 fps: 150 is 48
   frames, 144 is 50, 160 is 45 (BN5's 142 became 144). Cuts then land on
   frames.
6. **Compose in `vX_Y_Z_music.py`** by the rules: two chords a bar, each
   coloured (sevenths, suspensions; a triad sample over another bass); a
   one-bar hook, answered, stated again, cadenced, its rhythm varied bar to
   bar; the backing's arpeggio (a sampled mallet, pluck or keys) thrown
   hard left and right note by note with BN's accents; the bass (a
   sampled bass) legato on the kick's places with falls and slides
   (`bend`); every one of them a FluidR3 GM instrument (gate 3), the
   source's square or wave giving its part's job, never its sound; short clipped drums on a syncopated kick; a
   chord sample and a low distorted stab between 120 and 500 Hz; a fill
   into every section; a drop that thins the band, kept short; an ending
   cadence that rings. The kit's own sampled instruments and
   `HARDWARE = 32768` are in `music_rules.md`, Mix and timbre.
7. **Check it without ears**: `scripts/music_check.py VERSION --ref FILE
   --source GAME SONG [--offset TICKS]` (or `--piece NAME`): "soundfont:
   every part on FluidR3 GM" (gate 3; a failure exits 1 and stops there)
   and "highs above 3 kHz" within a point of the recording's;
   every part's motion beside the source song's, "busier than the source:
   none" (`music_rules.md`, Discipline); no bar near clipping, loudness steady through a
   section, the four-band balance and the punch near the reference's (sketch A
   against "Surge of Power!": 54/31/13/1 against 57/28/13/1, 7.4 dB
   against 7.8), the lead's rubs against the harmony read one by one (a
   piece names its `CHORD_SAMPLES`), and `roll.png`, the score drawn, for
   the hook's returns. You cannot hear it: say so, and ask the owner to
   listen.
8. **Set `BANNER`** (from, seconds: about 2.9): the 3DS HOME Menu plays it.
   The piece's most recognisable moment: its hook at full strength, or its
   last cadence. A piece with a `SOUNDFONT` also sets `BANNER_AUDIO`
   (`3ds/banner-VERSION.wav`) and writes it with `python3
   tools/trailer_music.py --write-banner --piece vX_Y_Z_music` after every
   change to those bars: the 3DS image has no soundfont and copies it.

A change to `tools/trailer_music.py` must leave every piece's render byte
for byte the same: hash `music.wav` of each version (and the banner,
`--banner --rate 32728`) before and after. It stays standard library
only: `build.py 3ds` renders the banner with it.

## 3. The footage

- Take scenes from the release pictures' runs: `from_shots(NAME, first,
  last)` (a `build.py` SCREENSHOTS entry, its `--input` and environment)
  and `from_clips(NAME)`. Add your own runs where none shows a moment.
  BN6-only scenes go in `BN6_ONLY`: they run with BN6's ROM alone, as most
  players have it.
- Several players at once (the Net Square, a trade, a NetBattle, the
  stands): `tools/trailer_online.py` starts a local server and up to
  eight Linux builds against it (`build.py linux`, `build.py server`),
  their scripts by the wall clock, since a visit plays at the clock's
  pace (0.13.0's `Visit`). A cut that has them gives `footage(keep)`,
  which the kit calls after `scenes()`.
- `--footage` captures eight runs at once (each run's environment goes to
  its container, so autopilot and plain runs mix freely). `--keep`
  reuses what is there; delete one scene's folder to retake it.
- `python3 .claude/skills/trailer/scripts/sheets.py scenes VERSION`, then
  look at every sheet and pick frames. Avoid the Custom screen's CHIP DATA
  TRANSMISSION, the BATTLE START banner and a chat mid-typing unless they
  are the point; a guardian's card, a Soul's flash, a chip landing are.
- A shot plays its scene from its first frame for its length; a scene
  shorter than that freezes on its last frame. Extend the run's `last`
  and retake it (0.12.0's BN6 battle needed 1000 game frames, not 800).

## 4. The look

- Inside the project's style, always (the owner's gate 1): the cut's own
  drawing borrows BN's screens and the site's PET frames, never a world
  outside the net.
- The game's picture stays whole and sharp: 4x nearest (960x640) in the
  1280x720 frame during play, 3x beside the chapter heading and 2x in
  the recap. A grid can mix whole frames at 1x and 2x.
- Draw everything else in the cut (PIL), never from the ROM: the project's
  logo (`linux/steam/logo.png`) is the one picture taken in.
- Keep a timeline of `Shot`s and `Words` in bars and beats (`F(bar,
  beat)`), so the picture follows the music. Transitions on the cut's
  beat; a quick cut inside a bar gets a faster one.
- Words: a headline, a kicker over it, a caption under it. Fit them: a
  caption shrinks until it fits its band, a title stays inside the
  monitor. Put them where they hide nothing the shot is about (a chat box
  at the bottom: words at the top).
- Japanese: the home page's Japanese text uses only names its pages
  already use or Capcom's Japanese ones you are sure of; leave out what
  you cannot name.

## 5. Review

- `--frames A,B,...` draws only those frames (seconds); `sheets.py pick`
  shows them large. Iterate there.
- A whole render takes about 80 seconds. Then `sheets.py frames VERSION`
  (every 12 frames) and look at all of it: overflowing text, a shot
  frozen or caught on a banner, words over the subject, a cut that reads
  as a glitch, a dead stretch.
- Check the maker's note against the homepage. Scan the QR in both
  encoded formats and check that the address stays legible at phone size.
- `ffprobe` the MP4 (`--entrypoint ffprobe` on the ffmpeg image): 1280x720,
  AAC, the length the plan says.
- **The gate report** goes with anything the owner is sent, a sketch or a
  cut: one line for each of the owner's gates, how it is met and the
  evidence (the look's sources; the seed song and what of it is kept,
  and `music_rules.md`'s five points of the measure; the soundfont
  programs played; the sketch he chose and when; what still waits for his
  word). A gate that cannot be shown met is fixed first, not reported.
- Send the MP4 to the owner (SendUserFile, `display: render`) with the
  gate report and what you could not check: the music by ear.

## 6. Make it current and show it

1. `CURRENT` and `VERSIONS` in `tools/trailers/__init__.py`;
   `python3 tools/trailer.py --keep` writes `docs/clips/trailer.*`. Delete
   any versioned copies: the folder holds the current trailer only.
2. Rewrite what describes it: the hero's `aria-label` and the
   `VideoObject` (name, description, `uploadDate`, `duration`) in
   `web/index.html` and `web/ja/index.html`; the README's alt text. Run
   `python3 tests/test_site.py`.
3. The release's notes open with it: `<a href="../clips/trailer.mp4"><img
   src="../clips/trailer-play.png" ...></a>`, which `tools/release_notes.py`
   pins at the tag. Make the trailer before the tag; one made after it
   goes up as a release asset, with the owner's go-ahead. The site's
   versions page plays it from that link by itself (`tools/site_versions.py`:
   the newest release's from `clips/`, an older one's where its notes
   point, its poster `trailer.png` beside `trailer-play.png`), so keep
   the link's shape.
4. The 3DS banner follows `BANNER` by itself; `build.py 3ds` checks it
   packs. Everything else (every page's preview picture, the AltStore
   header) follows the file name.
5. Commit on dev. The site changes when dev reaches main, which is the
   owner's call, as editing a published release is.
6. Add the trailer to `lessons.md`: its concept, its devices, the owner's
   words on it.
7. After the tag, YouTube: the youtube-publish skill
   (`.claude/skills/youtube-publish/`) makes its 4K master with
   `python3 tools/trailer_youtube.py VERSION`, uploads it to the channel
   and the trailers' playlist with the cut's thumbnails
   (`tools/trailer_thumbnail.py`, made and looked at with the cut, before
   the owner sees it) and its title's hook, and writes its id into
   docs/project/youtube.md.

## Pitfalls met

- The linuxserver ffmpeg image refuses `-u` without `--entrypoint ffmpeg`
  (or `ffprobe`) for anything but the kit's own encode call. Name every
  container, kill only your own, mount nothing from `/tmp`.
- A heredoc that holds markdown or code must be quoted (`<<'EOF'`), or
  the shell runs its backticks.
- `tools/trailer.py` run as a script imports itself as `trailer`, so the
  cuts and the entry share one `WORK`. Keep cut modules free of import-time
  state.
- After moving or refactoring the kit, draw an old cut's poster frame and
  compare it with its published poster: 0.3.0's came out pixel-identical.
