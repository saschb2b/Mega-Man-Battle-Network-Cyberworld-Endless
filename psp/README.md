# The PSP build

The game for a PSP-2000, PSP-3000, PSP Go or PSP Street (E1000) with
custom firmware (6.61 PRO or ARK-4): an `EBOOT.PBP` for the memory
stick's `PSP/GAME` folder, with its XMB icon and background. A PSP-1000
has 32 MB, not the 64 the game needs: it is not supported. A release
carries it from 0.22.0 as `cyberworld-endless-psp.zip`; it has been
played in PPSSPP, not yet on a PSP (docs/engine/emulation/psp-and-ds.md).

Its GBA core is gpSP, not mGBA: mGBA's interpreter takes 19 to 25 ms of
the PSP's 16.7 ms frame, gpSP's dynarec, written for the PSP's CPU,
about 7. gpSP is GPL-2.0, so the PSP's build, which links it in, is
distributed under the GPL's terms; its source is this repository with
`docker/gpsp-cyberworld.patch` over gpSP's pinned commit
(`docker/gpsp.sh`). The release's zip carries gpSP's and mGBA's licenses
and a `SOURCE.txt` that says so.

## Playing

- Unpack `cyberworld-endless-psp.zip` onto the memory stick's root: its
  `PSP/GAME/cyberworld-endless/` holds the `EBOOT.PBP` (on a PSP Go's own
  memory, `ef0:/PSP/GAME/`). The game shows on the XMB under Game, Memory
  Stick. A new version is the new zip unpacked over it; the saves beside
  the EBOOT stay. The PSP plays offline, so it does not look for one.
- Put your own unmodified ROMs, USA or Japanese, of BN6 Cybeast Gregar
  (`.gba`), BN5 Double Team DS (`.nds`) and either BN4 Red Sun or Blue
  Moon (`.gba`) in `PSP/GAME/cyberworld-endless/rom/`. The game also checks
  `ms0:/ROMS/GBA`, `ms0:/ROMS` and `ms0:/PSP/GAME/gpSP`. File names
  are up to you. Each file is verified before play.
- Saves, `settings.ini`, `keys.ini` and `log.txt` are beside the EBOOT.
- The GBA's buttons are on the PSP's: Cross is A, Circle B, L and R,
  START and SELECT, the D-pad or the analog nub. Triangle opens the Data
  Capsule. Options' Controls moves them.
- Not on a PSP: online play (the Net Square, NetBattles, trades, the
  DeepNet), the anonymous statistics, the second screen, rumble and the
  voxel views. It also leaves out [some fluff](../docs/engine/emulation/small-handhelds.md)
  to fit: fewer sparkles in the garden's games, two looks on a Glitch layer
  instead of three, a coarser light in the story's scenes, and BN5's songs
  from BN6's sound engine. The game itself is whole.
- `nt-warrior.ctv` beside the EBOOT is what plays on the TV at Lan's home.
  Without it the TV shows BN6's picture.
- HOME and Exit Game end it at once: the run goes on from its last
  checkpoint (a layer's start, a guardian arena's door).

## Building

Refresh a local PSP image after a change to `docker/gpsp-cyberworld.patch`
or `docker/sdl2-psp.patch` (last on the evening of 23 December 2026; with
an older one the build stops at `cw_bgr555`):
`docker build -t cyberworld-psp -f docker/Dockerfile.psp docker`. It
contains the small SDL2, gpSP's settings and the audio-only mGBA library.

```sh
python3 build.py psp    # build/psp/EBOOT.PBP
```

It builds in `docker/Dockerfile.psp`: pspdev's toolchain (pinned by its
digest; GCC 15 for the Allegrex), SDL2 with its GU renderer and little
else (`docker/sdl2.sh psp`, `docker/sdl2-psp.patch`), gpSP with
the game's additions (`docker/gpsp.sh psp`: libretro gpSP's pinned
commit, `docker/gpsp-cyberworld.patch`), and the parts of mGBA the music
player uses (`docker/mgba.sh psp` builds the PSG, timing, sync and blip
buffer). The Makefile builds with `CORE=gpsp`
(`CW_GPSP`), links the game as a PRX (`psp-fixup-imports`,
`psp-prxgen`), writes `PARAM.SFO` with `MEMSIZE=1` (the PSP-2000's and
later's 51 MB for homebrew) and packs the EBOOT with the icon
(`psp/icon0.png`, `tools/app_icon.py`) and the background
(`psp/pic1.png`, `tools/steam_art.py`).

What differs from the other builds:

- **The start** (`src/core/start_psp.c`): the heap all the memory the
  PSP gives but 256 KB for the other threads, a 256 KB stack, the CPU at
  333 MHz, the folder beside the EBOOT, `log.txt` and the ROM's places.
  SDL2main names the module and starts the main thread.
- **The GBA core** (`src/emu/emu_gpsp.c`, `src/emu/hook_gpsp.c`): gpSP's
  MIPS dynarec. The ROM is the player's own bytes, read in 32 KB pages:
  a page the engine writes is copied first, the free space past the game
  is one page of 0xFF until written, so the ROM is held once where
  mGBA's builds hold a 16 MB copy beside it. The hooks are a table
  gpSP's translator reads, calling out before a hooked instruction runs;
  no BKPT is written. gpSP skips BN6's wait for VBlank itself (the idle
  hook is off). Its states are gpSP's own with the cart's save RAM after
  them: another system's checkpoint does not load on a PSP.
- **Memory**. Gregar, the prepared Double Team DS data and BN4 occupy
  24 of the 51 MB. [Small handhelds](../docs/engine/emulation/small-handhelds.md)
  has the rest of the budget and what the PSP leaves out for it
  (`src/core/lean.h`). The host model (`tools/heap3ds.py --cases psp`)
  still uses mGBA.
- **The picture** fills the 480x272 screen at 1.70x, smoothly from 1x:
  the PSP's 2 MB of video memory holds no sharp texture beside the
  canvas. It stays in the GBA's own 16 bits from gpSP to the screen
  ([a frame in the PSP's own pixels](../docs/engine/emulation/psp-and-ds.md#a-frame-in-the-psps-own-pixels)).

## Testing on a PSP and in PPSSPP

- **PPSSPP**: `tools/psp_play.py` plays the EBOOT through nine scripted
  sessions, from the title to a guardian, in PPSSPP's headless runner with
  the 51 MB a PSP gives, and judges each by its frames, its heap and what
  SDL refused ([the PSP's build played in PPSSPP](../docs/devtools/psp-play.md)).
  Its times are emulated, a cycle an instruction: the least a PSP takes.
- **args.txt and env.txt** beside the EBOOT stand in for the command
  line a PSP's start has not: `args.txt`'s words follow argv's (`--scene
  emu` starts in a run's first layer), and `env.txt` sets a variable a
  line (`CYBERWORLD_AUTOPILOT=1`, the autopilot).
- **frame_log** (`frame_log = on` in `settings.ini`): a line a second in
  `log.txt`, its frames, their times and the heap in use and at most. In a
  PPSSPP of your own, which gives 5 MB more than a PSP, "at most" has to
  stay 5,120 KB under the heap's size. `psp: no room in the heap for N
  bytes` is an allocation that failed, `psp: SDL:` an error of SDL's.
- On a PSP: the frames' times in `log.txt` at 333 MHz, a run to its
  first guardian with the heap's "at most" under its room, HOME's exit
  and CONTINUE.
