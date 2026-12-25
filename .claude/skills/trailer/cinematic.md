# The cinematic trailer

The kind a release with a name gets, from 0.30.0 on. The owner, 24
December 2026: "Trailer this time shouldn't be so technical just showcasing
new features one after an other. It should be a cinematic trailer build
around a nice update title. Showcasing the story arc (no spoilers), the
friendship system (not from a technical side. cinematic) and then shortly
the rest." They pointed at No Man's Sky, which conveys "their updates with a
cool name and cinematic trailer it always feels so polished, vast and
exciting to jump in again", and gave one of its update trailers to study.

A blueprint trailer answers "what is new". This one makes somebody want to
be there, and says one thing: the name.

**Take the reference's grammar, never its accent.** The owner on the first
draft, which had both (25 December 2026): "like the cut", and "the music is...
not fitting. seems to lean too heavy on the no mans sky reference. we should
more lean into our previous music and arrange something new polished from
that. it doesn't really feel like a cinematic mmbn trailer yet". So how long a
picture stands, how few words there are and where the silence is come from
the reference. All that is read and heard is ours: the logo's own letters,
the band and the tunes of our trailers, a PET that rings, "Jack in!" as the
door it all goes through, battles in the middle of it. A fan who hears it
from the next room knows the series.

## When

- **The release has a name and a reason for it** (a story, a place, a mood
  that runs through it): this kind. It is the default.
- **The release is a list** with nothing that ties it together, or its news
  is a system that has to be understood to be wanted: `blueprint.md`.
- Never both in one cut. No chapter cards, tags, captions, narrator,
  counts or recap grid in here, and no shot that needs a word to be
  understood.

## What the reference does, in numbers

Taken from the owner's file (55 s, 60 frames a second), and what of it holds
for a game of 240 x 160 pixels with chat boxes.

| There | Here |
| --- | --- |
| 28 shots in 45 s, most 1.5 to 1.9 s, the longest 3.9, the last run 0.9 to 1.2 | The same, but a line in a chat box needs its reading time: a talking shot stands 1.5 to 2.5 s, the opening may stand 4. |
| It opens near black (15 of 255) and most pictures stay dark, one strong colour each, a few bright ones between | The lab at night, a dark layer, the net's own backgrounds. Bright rooms are rare and count. |
| One subject a picture, a small figure before something huge | MegaMan on a narrow bridge with a galaxy under him. Pick layers for what lies behind them (`x22`, `x3`). |
| Every shot moves, slowly, one way; none shakes or zooms fast | A push of the whole frame, about 4% of its size in a shot. A walk or a pan of the game's own is better still. |
| No HUD, no buttons | `--film on` (below). A HUD stays only where the area's own game is on it. |
| 14 labels of 2 to 4 words, small, thin, white, one corner, 1.5 s each, several shots without | The chat box is our close-up and counts as a word. In the story and with the friends nothing else is written. Labels only in the quick run, in our logo's letters. |
| Brand and update name over the first picture, in the first 4 s, then the name never again until the end | The same (the owner, 25 December 2026: "maybe our nice title + logo and then the update title below that. like in the no mans sky reference"): the lockup over MegaMan running through the Net, the logo a part a hit and the update's name under it, 3.2 s. |
| The logo comes out of white and stands 8 s in near silence | White, the one low hit, the name by itself, 4 s, and under it the tune goes on softly. |
| Loudness climbs from -20 to -14 dB over 35 s, 2 beginnings a second at first and 6 at the densest; the bass is held back to an eighth before the end and is nine tenths of it after | The arc below. `scripts/arc_check.py` measures ours. |
| A breath of 0.3 to 0.5 s, 6 to 9 dB down, before each big picture | The same. |
| 17 of 29 cuts fall on a hit | Every cut from the first beat on does: a frame is a tick. |

## The arc

Six parts, about these shares of 70 to 84 seconds:

1. **Whose it is** (3 seconds). The lockup over a moving picture of the
   game. Three hits, a run, a chord, and it is gone.
2. **Quiet** (a fifth). One place, one person, one line. One sound at a
   time, with room round it. Something goes wrong, and then it is dark.
   0.30.0 spends 11 seconds in one room.
3. **The way in** (a quarter). A phone, a door, and the first big picture
   comes with the first big chord. Two battles, half a bar each. Then
   somebody by themselves again: a big picture only stays big beside a small
   one.
4. **Who is there** (a fifth). People before places. A line that asks, a
   picture that answers.
5. **The rest** (an eighth). Eight or nine pictures of two beats (0.8 s)
   each, one twice as long, three blows, and the only labels. The music at
   full. It ends on a stop, never a fade.
6. **The name** (a sixth). One small thing in the dark, the fall, white, the
   hit, the name. After it one quiet line that turns the beginning round,
   then the maker's note for four bars, then the end card.

Pick a **refrain**: a line from the start that comes back changed at the
end (0.30.0: "...Five more minutes.", said by Dad, then by Lan). Pick a
**motif** for the eye that the name means (a thin line of light: in the
plug, across the night, under the labels and the name). The music tells it
too: 0.30.0 has a call of three notes, which a phone rings, an unknown
caller never gets past, and the fourth answers under the name.

## The name

One or two words, a promise, easy to say, true to the release, not a
feature's name. Write five with a line each on why, take one for the cut,
and let the owner choose: `TITLE` in the cut's shot list is the only place
it stands. Say it aloud after "Cyberworld Endless:". It is seen twice, under
our logo at the start and alone at the end, always in the logo's letters
(`cinema_letters.py`, `cinema_title.py`).

## Rules

**Picture**
- Whole gameplay frames only (AGENTS.md). The frame is 3:2 and the screen
  16:9, so it stands as high as the screen, never cropped, and its own edge
  goes on into the sides, out of focus and falling into the dark. No window
  round it, no pattern beside it. `cinema.py`'s `placed` refuses a push that
  would cut any of it off.
- 60 frames a second, as the game runs. A take is a scenario's steps and
  then its film (`cinema_takes.py`), so it waits for what the game does.
- The game's own Depth lighting (Options, Display) lights the net, the town
  and battles for the camera: soft shadows and glow at the screen's scale.
  Story scenes and menus stay plain. Say in the report that players find it
  off.
- A lit take, looked at large, finds what play does not. Look where the
  hidden HUD would be, along the frame's four edges and under everybody's
  feet. 0.30.0's showed the PET's icon and the areas' gauges standing in the
  world as if they were people, a Navi without a head behind the HP box,
  others cut off at a layer's edge, and warp pads on end. Such a find is
  mended in the game, never painted over in the cut. Then film the takes
  again: the same steps give the same frames, and `scripts/sheets.py
  retaken VERSION OLD` shows whatever else the change has moved.
- **MegaMan walks in straight lines.** The owner on the second draft (25
  December 2026): "thee first scene has megaman walk "wiggly" which we have
  often in recordings and i want that gone for good and for future". The
  autopilot now holds one way until the path turns, and a take he wiggles in
  is refused as it is filmed, with a picture of the place
  (`docs/devtools/headless-shot.md`, A walk recorded). Walked by hand
  (`hold`), give him one way at a time and let him stop before he turns back.
- Lay a lit frame beside the same frame plain before the cut is built: where
  the plain one looks better, the light is at fault. The owner approved
  0.30.0's second cut and then saw its light ("it doesn't look good"), and
  the look was made anew (`docs/engine/voxel.md`, What the first look got
  wrong).
- A cut goes from dark to bright or from wide to near, never between two
  pictures of the same kind.
- The picture under a lockup is smaller than the screen and stands low, so
  the letters have room. Let it sink into the dark at its top and its sides
  (`sunk`), or its edge runs right under the logo.
- The still is what most people see of it: the README, the notes and the
  site show it before anybody presses play. It is a whole frame of the
  picture that says the name best, the lockup in its dark (`POSTER`,
  `PLAY_POSTER`), not the title card.
- Look at every frame that is used, not at a sample of them.

**Words**
- About one word a second over the whole cut, chat boxes and labels
  together (0.30.0: 17 boxes and 7 labels in 77 seconds). A box is on until
  it can be read twice, a beat at least after its last letter. Where the game
  closes it sooner, `hold` keeps that frame of the take while the push goes
  on. A shot names its boxes' frames (`says`), and `arc_check.py` counts.
- A line has to be understood by somebody who sees only this cut, and be
  what a person says. The owner sent back one of the game's own that was
  neither (0.30.0's scene at the window). It was mended in the game, then
  filmed again.
- No box may be caught empty, opening on the next speaker, or half typed
  at its cut. The game clears a box a few frames before the next one, so
  this shows only in a shot's last frame: lay every cut's two frames side
  by side (`scripts/sheets.py joins VERSION`). A cut of 0.30.0 that had been
  looked at twice still had three such boxes.
- Labels: one to three words, no verb where a noun does, no full stop, no
  number. A label names what the picture shows, never what it is worth. It
  stands in the lower left in the logo's letters, on a thread of light it
  runs in along from the screen's edge within four frames, and stays for the
  whole of its shot: the first ones faded in and nobody could have read one
  in 0.6 s. A picture that has its own words gets none.
- No version, no date, no "out now", no "featuring" before the end card.
  The end card is quiet: the lockup, where it is, whose games it plays with,
  that it is a fan project.
- **The maker's note stays**, in this kind too. The owner, asked about a cut
  without it (25 December 2026): "and the coffe and qr code slide needs to
  stay". Four bars before the end card, after the story has had its last
  word: who it is from, the homepage's words, the address in full and its
  code, which stand still for all of it (`blueprint.md` has the rules). It is
  a scene like the others, not a card: 0.30.0's stands beside the Net Café's
  counter under its coffee sign, the picture falling into the dark where the
  words are (`cinema.py`'s `aside`), the tune on the music box over the
  café's plucked strings.

**Sound**
- **The house band leads.** It is the one the owner knows and likes from
  every trailer since 0.17.0 (`house_music.py`), its highs held down as
  0.25.0's, and `tools/trailer_band.py` plays it as a GBA does, in stems, at
  48 kHz. An orchestra stands behind it, 8 to 12 dB under, and comes forward
  only where the band has a rest. The first draft was all orchestra and
  sounded like somebody else's game.
- **The tunes are ours and known.** Take one or two the owner has approved,
  give each to somebody, and find what they share. 0.30.0's come from 0.17.0
  (it falls from F to C) and 0.24.0 (it climbs from the same F to the same
  C). A quiet scene has a tune at half its pace on a music box, with a square
  a whisper under it, instead of a held chord and a drone.
- The gates of `SKILL.md` hold for what is new: habits, never notes, every
  part on the soundfont.
- One hit in the whole piece, under the name. Before it the music stops on a
  chord that asks. The hit is the answer.
- Numbers to aim for (0.30.0): the quiet scenes at -27 LUFS, the band's at
  -12, the name's first second at -9, the opening 5 dB under that. The
  spectrum of the band's parts within a few points of the last approved
  piece's (`music_rules.md`), about 5% of it over 3 kHz.
- Keep the low boom under the band: at the band's own level it took 40% of
  the energy and the limiter held everything else down by 7 dB.
- What the picture does has a sound of our own: keys, a switch, a PET that
  rings the tune's first notes, a chat box's letters, air. Never one of the
  game's, and never on every cut.
- Silence is written, not left over: at least two places where nothing
  plays, and the hall shut there (`HALL`'s `shut`).
- 150 beats a minute: a tick of the score is a frame, a beat 24, a bar 96.
  Sounds and notes are laid on shots by their names (`AT`, `seen`), so a
  shot made longer takes them along.

**Restraint**
- The trailer knows more than it says. It shows no answer, and does not
  hint that there is one where the game keeps quiet.
- **Spoilers.** Read what the story keeps back before the first take, and
  write the list into the footage's docstring by where it stands in the
  docs, not by what it is: a comment is public too. Show what a new player
  sees in the first ten minutes and moods without a question. The report
  names the pictures that come closest.
- If a shot is there because the feature was work, it goes.

## Its gates

The owner's five in `SKILL.md`, and these:

6. The name stands under our logo at the start and alone at the end, nowhere
   between, and the owner chose it.
7. `scripts/arc_check.py VERSION` ends well: quiet after the opening, a
   silence on the way, the loudest moment under the name, every box read, no
   shot over 5 s but the maker's note, no label over 4 words, 84 s at most.
8. Every frame of the cut was looked at against the story's list, by
   somebody who has read it, and nobody walks in a wiggle.
9. It works without its labels, and the first ten seconds work without
   sound.
10. Somebody who knows Battle Network would name the series from the sound
    alone, and from any one second of the picture.

## Making one

1. **Read** the CHANGELOG, then the story's docs. Write five names. Write
   the cut as sentences, one a shot, before any footage.
2. **Scout** with the game's own dev scenes (`--dev story=N`, `--net-biome`)
   and look at sheets. A good minute of footage is worth an hour of search:
   the wide shots carry the promise.
3. **Film** (`vX_Y_Z_footage.py`): `python3 tools/trailer.py VERSION
   --footage`, two games at once. `--film on` hides the HUD and prompts,
   `--film hud` keeps what an area's game is played with. Look at every
   take large before the next step. A fault of the game's that is found in
   the finished cut costs another filming and another render.
4. **Lay the list** (`vX_Y_Z_shots.py`): every shot with its take, its first
   frame and its length on the beat. The list is the cut. Change it, and
   picture and music follow.
5. **Sketch** the music (gate 4): two or three pieces of 20 to 30 s that
   each go the whole way from quiet to the hit, each on another of our tunes
   (`sketch_lifeline_a.py` has the form). Then the piece on the list, its
   parts laid by the shots' names.
6. **Measure**: `scripts/music_check.py --piece NAME`, `scripts/arc_check.py
   VERSION --parts DIR` for the arc and each part's level under each shot.
   A tune under its own accompaniment, a part nobody can hear and a second
   big hit show there. Read a pad's chord against the tune over it: a
   semitone nobody minds in the band is alone in a quiet scene.
7. **Draw** some frames, then all of it (`python3 tools/trailer.py VERSION
   --keep`), and look at sheets of every sixth frame, then at its joins.
8. **Send** the owner `review.mp4` (1080p, 60 frames a second), the
   sketches and the names. `docs/clips/trailer.*` stays what it was until
   they have said yes (`SKILL.md`, 6).

| Part | Where |
| --- | --- |
| Filming at 60 frames a second, lit or plain | `tools/trailers/cinema_takes.py`, the game's `--film` (`docs/devtools/headless-shot.md`) |
| The list: `Shot`, when each begins, where a take's frame lands | `tools/trailers/cinema_shots.py` |
| The picture: the frame in its own light, the push, a label, the line of light, out of white | `tools/trailers/cinema.py` |
| Words in the logo's letters, and the lockup | `tools/trailers/cinema_letters.py`, `cinema_title.py` |
| The house band in stems at 48 kHz | `tools/trailer_band.py` |
| The orchestra: FluidR3 GM at 48 kHz in a hall, our own sounds, the limiter | `tools/trailer_orchestra.py`, `docker/Dockerfile.cinema` |
| The first one | `tools/trailers/v0_30_0*.py`, its tunes and voices in `lifeline_lib.py`, its sketches `sketch_lifeline_a.py` and `_b` |
