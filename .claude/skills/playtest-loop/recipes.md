# Playtest recipes and field notes

**Replay a report's moment** (on the session's own build, or it diverges):

```sh
CYBERWORLD_STATE_POS=1 CYBERWORLD_PLAY_BIN=$PWD/.build/play/kai/bin/cyberworld \
  python3 tools/play.py replay kai rp --until FRAME
CYBERWORLD_PLAY_BIN=$PWD/.build/play/kai/bin/cyberworld \
  python3 tools/play.py do rp "hold DOWN 30; wait 4" --every 5
python3 tools/play.py stop rp
```

`pos X Y Z` in the state is MegaMan's world position: compare before and
after to settle "my input was eaten". To watch memory the state doesn't
show, print it next to `pos` in `director_describe.c` for the replay only (a
throwaway line; the RNG seed is `0x020013F0`), and remove it before
committing.

**Watch a guardian fight** (for its warning line, or its balance):
`scripts/guardian_scan.sh NAVI BIOME` finds a seed whose layer-3 guardian in
that area is NAVI; `scripts/guardian_entry.sh NAVI BIOME SEED` walks the
autopilot to the arena and prints where MegaMan steps in;
`scripts/guardian_watch.sh NAVI BIOME SEED X Y DIR` places MegaMan short of
it, walks in, fights in god mode and saves four sheets;
`scripts/montage.py NAVI` packs them into one picture. The pools are in
`src/core/run.c` (biome indexes by their order there). A later act's
guardian: `DEPTH=12 GUARD=1` before the entry and watch scripts (layer 12,
NAVI guarding it whatever the area's pool).

**A guardian's damage against the persona's HP**:
`scripts/guardian_stand.sh NAVI BIOME SEED DEPTH HP [X Y DIR]` fights him
with MegaMan at HP (`--dev hp=N`) on his panel firing the buster, and
prints each hit and how long MegaMan lasts. Before a session meets a
guardian it has never fought, run it for him and for the guardian the
persona last beat, at the persona's HP: in s52's sweep, act 4's Colonel
dealt 21 HP a second to act 3's ElecMan's 11, and act 4's guardians
ranged from 8 (TomahawkMan) to 29 (DustManEX).

**Every act's answer chips**: `build.py pacing` ends with the Net Dealers'
answers per act and element (`+` over the cap). Read it after any change
to the chip pools, the bands or the dealer.

**A layer and the arrow's walk**: `CYBERWORLD_STATE_POS=map` adds the whole
layer to a session's state (`.` floor, `^` raised floor, `*` the
arrow's walk, `+` where it aims, `@` MegaMan, letters the objects), and the
state names the arrow's way; `scripts/follow_arrow.py NAME` walks the way it
shows and prints each panel. Use them when a persona reports going in
circles.

**Talk and shop screens**: `shot` from `layer --run-depth D --talk
shop:430` (`tools/cw.py shot "layer --run-depth D --talk shop:430"`) opens
a layer's chat on frame 430 (`npc`, `shop`, `heal`, `programs`, `gift`,
`challenge`, `undernet`, `gate`), its state and picture in the one call.

**Sweeping ahead in one call each**: `shot` from a route (`battle`,
`jukebox`, `hp`, `pet/megaman`) with the seed and depth the persona will
reach, `until` for what takes long (`CYBERWORLD_AUTOPILOT=1 layer --seed S`
until `layer>=3`; a guardian's fight until `guardian~beaten`), `picture:
false` while the state's `screen` and `doing` lines say enough.

## Pitfalls

- The autopilot presses START every 480 frames: it pauses battles. Watch
  fights without it (`guardian_watch.sh`).
- After a battle starts, wait about 200 frames before START and A on the
  Custom screen, or both are lost to its slide-in.
- `play.py` sessions share nothing but the ROM: run several in parallel
  under different names (`scan*`, `w*`), and stop them after.
- The persona's frame numbers are from its own history file; its "f~"
  guesses can be off by hundreds. Use its frame index or `history.txt`.
- A history rewrite of shared commits needs the user: don't force it.
- `tools/play.py` runs `build/linux/cyberworld`: after a change, `build.py
  linux` before a check in it (`build.py` alone builds host and aarch64;
  a check on the stale build read as the fix not working). The MCP's
  `shot` and `play` run the host build and rebuild it first where a
  source is newer; a pinned session (`bin.pin`) keeps its own copy.
- A fix that grows a listed function fails `build.py lint`: split the new
  code into a function of its own rather than `--update` the baseline
  (session 45's fixes did so three times).
