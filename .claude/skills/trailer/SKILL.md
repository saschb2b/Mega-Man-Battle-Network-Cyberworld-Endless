---
name: trailer
description: Create or revise the Cyberworld Endless release trailer, cinematic or on the blueprint, with its title, shots, music, art, thumbnails and placement. Use for release videos and minor releases that change how the game looks or plays.
---

# The trailer

A release that changes how the game looks or plays gets a trailer of its
own, and it replaces the last one everywhere (`tools/guide.py trailers`). The
project's face changes with the game instead of piling up.

## Two kinds, and which one

| | Cinematic: `cinematic.md` | On the blueprint: `blueprint.md` |
| --- | --- | --- |
| For | **a release with a name: the default** | a release that is a list of features, or whose news has to be understood to be wanted |
| Says | one thing, the name, by its people and places | what is new, a chapter each |
| Has | the whole screen, silence, few words, one hit, the name under our logo first and alone at the end, the house band before an orchestra | chapters, captions, a recap, Dad as the host, the house band |
| The owner | 24 December 2026: "Trailer this time shouldn't be so technical just showcasing new features one after an other. It should be a cinematic trailer build around a nice update title" | 15 November 2026: "stable trailers. like a blueprint. So that not every trailer looks completetly different" |

Say in the brief which kind it is and why. Never mix them. The gates and
steps below hold for both, and where a kind's own file says otherwise, that
file holds. Whichever it is, the last trailer's shots, tune and motif are
not used again.

Read the kind's file first, then `lessons.md` (the trailers made so far and
what the owner said of each) and `music_rules.md` before writing a note.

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
   owner: "it is totally not in our design style." In a cinematic trailer
   the footage is the look: the whole screen is the game's.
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
   sketch step): two or three sketches from the chosen song, in the
   soundfont, rendered to `.build/trailer-sketches/`, sent to the owner.
   They choose one, and it is grown into the piece. Where the owner is away
   and wants a first cut to look at, it is laid on the one believed in and
   the choice stays theirs. Never skipped for time (0.16.0's first piece
   skipped them).
5. **The owner sees the cut before the tag.** The render goes to them; the
   release waits for their word. A green `music_check.py`, sheets that look
   right and tests that pass are the agent's own checks, never their
   approval.

## The parts

| Part | Where |
| --- | --- |
| A cut: footage, look, `VERSION`, `POSTER`, `PLAY_LABEL`, `compose(only)`, and `THUMBNAILS` and `YOUTUBE_HOOK` for YouTube | `tools/trailers/vX_Y_Z.py`, its runs in `vX_Y_Z_footage.py`, its music in `vX_Y_Z_music.py` |
| Which is current, and which may be rendered before it is | `CURRENT`, `VERSIONS` and `PREVIEWS` in `tools/trailers/__init__.py` |
| The shared kit: capture (two games at once), `from_shots`, `from_clips`, `shot`, encode, the play poster, the review copy | `tools/trailer.py` |
| What makes a Battle Network theme, as rules with their numbers; why 0.13.0's piece read as generic | `music_rules.md` |
| Sketches for the owner's ear before a piece (not cuts) | `tools/trailers/sketch_*.py` |
| Its YouTube thumbnails, an SVG each drawn by Chrome | `tools/trailer_thumbnail.py`; the youtube-publish skill's `thumbnail.md` |
| Helpers for this skill | `scripts/song_habits.py`, `scripts/music_check.py`, `scripts/sheets.py`, `scripts/arc_check.py` (a cinematic cut's loudness and shots) |
| **Cinematic** | |
| Takes at 60 frames a second, the list of shots, the picture, words in the logo's letters | `tools/trailers/cinema_takes.py`, `cinema_shots.py`, `cinema.py`, `cinema_letters.py`, `cinema_title.py`; the first cut is `v0_30_0.py` with its `_shots.py`, `_footage.py`, `_music.py` |
| The house band in stems at 48 kHz, the orchestra behind it (FluidR3 GM in a hall), our own sounds, the limiter | `tools/trailer_band.py`, `tools/trailer_orchestra.py`, `docker/Dockerfile.cinema`; the first piece's tunes and voices `lifeline_lib.py` |
| **On the blueprint** | |
| Its fixed half: the house look (the frame, the slots' pictures, `Trailer`, `Segment`, `Shot`, `Tile`, `Narration`) and the house band (`form`, `arrangement`, `sketch`) | `tools/trailers/pet.py`, `tools/trailers/house.py`, `tools/trailers/house_music.py` |
| Its footage's runs: `SCENES`, and `MARKS`, what each sample shows | `tools/trailers/vX_Y_Z_footage.py` |
| The narrator's talk: Dad saying `CYBERWORLD_NARRATE`'s boxes in BN6's own chat box | `--talk narrate:FRAME` (`src/director/director_dev.c`) |
| Online footage: a local server and several headless games at once in its Square, each with its data folder, name and script | `tools/trailer_online.py` (a cut's `online_scenes()` and `footage(keep)`) |
| Its music: `arrangement()`, `instruments()`, `BPM`, `BARS`, `TAIL`, `MIX`, `DS_ENV`, `DS_GAIN`, `DS_LEVEL`, `REVERB`, `BANNER`, and optionally `HARDWARE`, `CHORD_SAMPLES`, `SOUNDFONT` and `BANNER_AUDIO` | `tools/trailers/vX_Y_Z_music.py` (standard library only: the 3DS build renders its banner, or copies its kept `BANNER_AUDIO`) |
| The Game Boy Advance's sound: squares, wave, noise, Direct Sound, MP2K's echo; a sampled kit of our own in the manner of BN6's (clipped drums, chord samples, a distorted stab, pitch bends) | `tools/trailer_music.py` |
| Sampled instruments from a soundfont (FluidR3 GM, MIT), cut into MP2K samples; the image that holds it, where such a piece renders (`render_any`), and its 3DS banner kept as our own audio (`BANNER_AUDIO`, `--write-banner`) | `tools/trailer_soundfont.py`, `docker/Dockerfile.music`, `3ds/banner-VERSION.wav` |

`python3 tools/trailer.py [VERSION] [--keep] [--footage] [--frames A,B]`
captures, renders the music, draws and encodes; only the current one
(`trailers.CURRENT`) writes `docs/clips/trailer.*`. Any other renders
into `.build/trailer-VERSION/out`: the earlier cuts, whose videos stay at
their release's tag, and the next release's while it is made (it is in
`PREVIEWS` from the start and becomes `CURRENT` at step 6).

## 1. The brief (before any code)

Read what the release holds from the merged pull requests (`git log
--merges vLAST..origin/dev`, every title), not from the CHANGELOG alone.
Then write down, in a few lines:
- **Its kind** (above), and why.
- **The release's headline**: what a player would tell a friend. The
  trailer shows that, not the whole game.
- **Cinematic**: five names with a line each and the one the first cut
  takes, the five parts as sentences, one a shot, the refrain and the
  motif, and what the story keeps back (`cinematic.md`).
- **On the blueprint**: the release's half (its accent, its field's motif,
  its cut, each from what the release is about; 0.22.0's saves: the RUN!
  button's green, packets climbing the net, a shot drawn in as a transfer
  fills), Dad's lines and what plays behind each box, and the slots in bars:
  the cold open's moment, each segment's card and shots in order, the
  recap's tiles (`blueprint.md`).
- **The seed song** (the owner's gate 2): two or three candidates from
  the ROMs, the feature's own theme first (0.16.0's Virus Battler plays
  BN6's 0x15), each with a line on why it fits the release; the sketches
  come from them and the owner's ear picks one.
- **The look's sources** (gate 1): what of the game the picture is built
  from, and how it differs from the last trailer's devices (`lessons.md`).
- **The claims**: every word on the screen checked against the CHANGELOG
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
3. **Sketch first, never skipped** (the owner's gate 4).
   - *Cinematic*: two or three pieces of 20 to 30 s, each on another of our
     approved tunes and the whole way from quiet to the hit
     (`cinematic.md`, Making one).
   - *On the blueprint*: three tunes on the house band, nine bars each
     (`house_music.sketch(TUNE)`, `sketch_house_a.py`; `blueprint.md`, The
     music). Steps 1, 4 and 6 are the band's, done once.

   They are modules beside the cuts (`tools/trailers/sketch_a.py`; not in
   `VERSIONS`), rendered with `python3 tools/trailer_music.py OUT.wav
   --piece sketch_a` to `.build/trailer-sketches/` as WAV and MP3 (ffmpeg in
   its image), and the owner chooses by ear (22 October 2026). The chosen
   one grows into the piece. Every sketch passes step 7's checks before the
   owner hears it, its parts moving as the source's do: they hear the
   difference (0.15.0's first sketch A, "all over the place").
4. **Write the habits down** as the piece's docstring, as
   `v0_3_0_music.py`, `v0_12_0_music.py` and the sketches do: tempo, key
   and mode, each channel's job, the kit's pattern, the form, then what
   this piece does with them. That docstring is the proof the piece is in
   the manner of the source and not a copy.
5. **Pick a tempo whose bar is whole video frames** at 30 fps: 150 is 48
   frames, 144 is 50, 160 is 45 (BN5's 142 became 144). Cuts then land on
   frames. At 60 fps 150 makes a tick of the score one frame.
6. **Compose in `vX_Y_Z_music.py`** by the rules (what follows is a theme
   for the GBA's band; a cinematic piece keeps its harmony, melody and
   discipline and takes its arc and sound from `cinematic.md`): two chords a bar, each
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

A cinematic trailer's takes are filmed by `cinema_takes.py`, 60 frames a
second, from the scenarios' own steps (`cinematic.md`). For both kinds the
kit runs two games at once and no more: the machine is somebody's.
`--footage` captures, `--keep` reuses what is there; delete one scene's
folder to retake it.

On the blueprint:
- Take scenes from the release pictures' runs: `from_shots(NAME, first,
  last)` (a `build.py` SCREENSHOTS entry, its `--input` and environment)
  and `from_clips(NAME)`. Add your own runs where none shows a moment.
  BN6-only scenes go in `BN6_ONLY`: they run with BN6's ROM alone.
- Several players at once (the Net Square, a trade, a NetBattle, the
  stands): `tools/trailer_online.py` starts a local server and up to
  eight Linux builds against it (`build.py linux`, `build.py server`),
  their scripts by the wall clock, since a visit plays at the clock's
  pace (0.13.0's `Visit`). A cut that has them gives `footage(keep)`,
  which the kit calls after `scenes()`.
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
- The game's picture stays whole and sharp. On the blueprint: 4x nearest
  (960x640) in the 1280x720 frame during play, 3x beside the chapter
  heading, 2x in the recap, and a grid can mix whole frames at 1x and 2x.
  In a cinematic trailer it stands as high as the screen, in its own light.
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
- A whole render takes about 80 seconds, a cinematic one (4000 frames at
  1080p) three minutes to `review.mp4` and four more for the other files,
  twice that on a busy machine. Then `sheets.py frames VERSION` (every 12
  frames) and look at all of it: overflowing text, a shot frozen or caught
  on a banner, words over the subject, a cut that reads as a glitch, a dead
  stretch, and anything the story keeps back.
- On the blueprint, check the maker's note against the homepage. Scan the
  QR in both encoded formats and check that the address stays legible at
  phone size.
- `ffprobe` the MP4 (`--entrypoint ffprobe` on the ffmpeg image): 1280x720,
  AAC, the length the plan says.
- **The gate report** goes with anything the owner is sent, a sketch or a
  cut: one line for each of the owner's gates and the kind's own, how it is
  met and the evidence (the look's sources; the seed song and what of it is
  kept, and `music_rules.md`'s five points of the measure; the soundfont
  programs played; the sketch they chose and when; what still waits for
  their word). A gate that cannot be shown met is fixed first, not reported.
- Send the MP4 to the owner (a cinematic one's `review.mp4`, 1080p at 60)
  with the gate report and what you could not check: the music by ear.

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
