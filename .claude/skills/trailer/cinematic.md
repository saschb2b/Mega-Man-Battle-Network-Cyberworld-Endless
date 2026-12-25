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
| 14 labels of 2 to 4 words, small, thin, white, one corner, 1.5 s each, several shots without | The chat box is our close-up and counts as a word. In the story and with the friends nothing else is written. Labels only in the quick run. |
| Brand and update name in the first 4 s, then the name never again until the end | The game's name in the black, small. The update's name only at the end: it has to be earned. |
| The logo comes out of white and stands 8 s in near silence | White, the one low hit, the name, 3 to 4 s. |
| Loudness climbs from -20 to -14 dB over 35 s, 2 beginnings a second at first and 6 at the densest; the bass is held back to an eighth before the end and is nine tenths of it after | The arc below. `scripts/arc_check.py` measures ours. |
| A breath of 0.3 to 0.5 s, 6 to 9 dB down, before each big picture | The same. |
| 17 of 29 cuts fall on a hit | Every cut from the first beat on does: a frame is a tick. |

## The arc

Five parts, about these shares of 55 to 70 seconds:

1. **Quiet** (a third). One place, one person, one line. One sound at a
   time, with room round it. Something goes wrong, and then it is dark. The
   opening of 0.30.0 spends 13 seconds in one room.
2. **The way in** (a quarter). A pulse starts, a door opens, and the first
   big picture comes with the first big chord. Then somebody by themselves
   again: a big picture only stays big beside a small one.
3. **Who is there** (a fifth). People before places. A line that asks, a
   picture that answers.
4. **The rest** (an eighth). Eight or nine pictures of two beats (0.8 s)
   each, the last one twice as long, and the only labels. The music at
   full. It ends on a stop, never a fade.
5. **The name** (an eighth). One small thing in the dark without music,
   the fall, white, the hit, the name. After it one quiet line that turns
   the beginning round, then the end card.

Pick a **refrain**: a line from the start that comes back changed at the
end (0.30.0: "...Five more minutes.", said by Dad, then by Lan). Pick a
**motif** for the eye that the name means (a thin line of light: in the
black, in the plug, across the night, under the name). The music has the
refrain too: four notes that fall the first time and rise the last.

## The name

One or two words, a promise, easy to say, true to the release, not a
feature's name. Write five with a line each on why, take one for the cut,
and let the owner choose: `TITLE` in the cut's shot list is the only place
it stands. Say it aloud after "Cyberworld Endless:".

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
- Lay a lit frame beside the same frame plain before the cut is built: where
  the plain one looks better, the light is at fault. The owner approved
  0.30.0's second cut and then saw its light ("it doesn't look good"), and
  the look was made anew (`docs/engine/voxel.md`, What the first look got
  wrong).
- A cut goes from dark to bright or from wide to near, never between two
  pictures of the same kind.
- The still is what most people see of it: the README, the notes and the
  site show it before anybody presses play. It is a whole frame of the
  picture that says the name best, the name in its dark (`POSTER`,
  `PLAY_POSTER`), not the title card.
- Look at every frame that is used, not at a sample of them.

**Words**
- About one word a second over the whole cut, chat boxes and labels
  together (0.30.0: 70 words in 70 seconds). A box is on until it can be
  read twice, half a second at least after its last letter. Where the game
  closes it sooner, `hold` keeps that frame of the take while the push goes
  on.
- No box may be caught empty, opening on the next speaker, or half typed
  at its cut. The game clears a box a few frames before the next one, so
  this shows only in a shot's last frame: lay every cut's two frames side
  by side (`scripts/sheets.py joins VERSION`). 0.30.0's second cut still had
  three such boxes.
- Labels: one to three words, no verb where a noun does, no full stop, no
  number. A label names what the picture shows, never what it is worth. It
  stands in the lower left, 40 pixels high at 1080, on a thread of light
  from the screen's edge, hard on the cut and for the whole of its shot:
  the first ones faded in within a corner's box and nobody could have read
  one in 0.6 s. A picture that has its own words gets none.
- No version, no date, no "out now", no "featuring" before the end card.
  The end card is quiet: the logo, the name, where it is, whose games it
  plays with, that it is a fan project. Nothing asks for anything.

**Sound**
- The gates of `SKILL.md` hold: one Battle Network song's habits and none
  of its notes, every part on the soundfont. `tools/trailer_orchestra.py`
  plays it at the full rate with a hall: a GBA's 8 bits have neither the
  quiet nor the room this needs.
- One hit in the whole piece, under the name. Everything before it that
  wants to be the big one is made smaller.
- Before it the music stops on a chord that asks. The hit is the answer.
- Hold the bass back from the quick run, and the run itself some 5 dB
  under the hit. Then the hit has the room to itself, and the limiter need
  not make it.
- What the picture does has a sound of our own: keys, a switch, a line that
  hums, air. Never one of the game's, and never on every cut.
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

6. The name is said once, at the end, and the owner chose it.
7. `scripts/arc_check.py VERSION` ends well: a quiet beginning, a silence on
   the way, the loudest moment under the name, no shot over 5 s, no label
   over 4 words, 70 s at most.
8. Every frame of the cut was looked at against the story's list, by
   somebody who has read it.
9. It works without its labels, and the first ten seconds work without
   sound.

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
5. **Sketch** the music (gate 4): three pieces of about 30 s that each go
   the whole way from quiet to the hit, in three moods. Then the piece on
   the list, in parts named after the list's.
6. **Measure**: `scripts/music_check.py --piece NAME --source GAME SONG`
   (its last line: no run of the song's own notes), `scripts/arc_check.py
   VERSION --parts DIR` for the arc and each part's level under each shot.
   A tune under its own accompaniment, a part nobody can hear and a second
   big hit show there.
7. **Draw** some frames, then all of it (`python3 tools/trailer.py VERSION
   --keep`), and look at sheets of every sixth frame, then at its joins.
8. **Send** the owner `review.mp4` (1080p, 60 frames a second), the
   sketches and the names. `docs/clips/trailer.*` stays what it was until
   they have said yes (`SKILL.md`, 6).

| Part | Where |
| --- | --- |
| Filming at 60 frames a second, lit or plain | `tools/trailers/cinema_takes.py`, the game's `--film` (`docs/devtools/headless-shot.md`) |
| The list: `Shot`, when each begins, where a take's frame lands | `tools/trailers/cinema_shots.py` |
| The picture: the frame in its own light, the push, thin words, the line of light, out of white | `tools/trailers/cinema.py` |
| The orchestra: FluidR3 GM at 48 kHz in a hall, our own sounds, the limiter | `tools/trailer_orchestra.py`, `docker/Dockerfile.cinema` |
