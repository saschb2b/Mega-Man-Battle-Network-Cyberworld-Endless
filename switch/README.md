# The Nintendo Switch build

The same game as every other build, for a Switch with custom firmware
(Atmosphère): a `.nro` for the Homebrew Menu. Homebrew is the only way
there: a game that runs and patches another game's ROM cannot be a
signed title.

## Playing

- Copy `cyberworld-endless.nro` into `sdmc:/switch/cyberworld-endless/`
  and start it from the Homebrew Menu. Open the Menu by holding R while
  you start a game: the game then has a title's whole memory. Opened from
  the Album, the Menu runs it as an applet, with less; `log.txt`'s first
  line says which, and how much it had.
- The ROM, Mega Man Battle Network 6: Cybeast Gregar, goes in
  `sdmc:/switch/cyberworld-endless/rom/`, or stays where Switch players
  keep GBA games (`sdmc:/roms/gba`, `sdmc:/roms`, `sdmc:/gba`). Any file
  name works: the game reads the header and checks the contents.
- Mega Man Battle Network 5: Double Team DS and Mega Man Battle
  Network 4: Red Sun or Blue Moon are required too. Each of the three can
  be the USA or the Japanese version.
  Put them beside BN6's ROM or in any of those folders. Their nets join the runs as on every other system
  (docs/GUIDE.md, What you need).
- Saves, `settings.ini`, `keys.ini` and `log.txt` are in
  `sdmc:/switch/cyberworld-endless/`.
- The GBA's buttons are on the Switch's buttons of the same names: A, B,
  L and R, Plus for START and Minus for SELECT, the D-pad or the left
  stick. X opens the Data Capsule. Options' Controls moves them.
- Online is as on every system: the gate in Lan's HP, the Net Square,
  NetBattles, trades and the DeepNet, over the console's own Wi-Fi.
- HOME closes it as any homebrew; a run is kept where MegaMan stands.
- **Updates**: at each start the game looks on GitHub for a newer
  version (Options' **Updates** switches it off). When one is out, the
  title says so, and A on Options' **Update to** line downloads
  `NAME.nro.update` beside your `.nro`; the game then ends, puts it in
  your file's place and has the Homebrew Menu start it
  (docs/engine/updates.md, The consoles). Your saves stay as they are.

## Building

```sh
python3 build.py switch    # build/switch/cyberworld-endless.nro
```

It builds in `docker/Dockerfile.switch`: devkitPro's devkitA64 with libnx
and its portlibs (SDL2 2.28, libcurl), and mGBA's library
(`docker/mgba.sh switch`: the whole core, as on the 3DS, without the
OpenGL ES 3 renderer mGBA turns on there). `switch/icon.jpg`
(`tools/app_icon.py`) is the Homebrew Menu's icon; `nacptool` gives the
title, the author and the version.

mGBA's library is built `-fPIE` as libnx's code is, never `-fPIC`: with
libnx's `-mtp=soft` the PIC build's thread-local reads came out wrong,
and the first log line of the core crashed the game as a run started
(discussion #524). The image's build fails where that read is not the
plain local-exec one.

What differs from the other builds:

- **The start** (`src/core/start_switch.c`): the sockets, the output to
  nxlink where the game came over it, else to `log.txt` beside the saves,
  the SD card's folders, the ROM's places and the memory the Homebrew
  Menu gave.
- **Pads** (`src/core/pads.c`): libnx's pads are one "Switch Controller"
  a player, which SDL's own mapping names by their places, an Xbox pad's;
  the game maps them by their labels, as SDL names a Switch pad's buttons
  elsewhere, so A is the button marked A.
- **The network** (`src/online/online_stream_curl.c`,
  `src/analytics/analytics_http.c`): devkitPro's libcurl 7.69 over the
  console's own TLS service, as the 3DS's libcurl with mbedTLS. The
  console trusts Let's Encrypt's ISRG Root X1 from its system 10.1.0 on;
  the game adds the roots it carries (`analytics_roots.c`) to the
  service's context before each connection (`CURLOPT_SSL_CTX_FUNCTION`:
  7.69 has no `CURLOPT_CAINFO_BLOB`), so an older system connects too.
- **A crash** (issue #925): before the system's "The software was
  closed", `start_switch.c`'s handler (libnx's
  `__libnx_exception_handler`) writes three `crash:` lines at the end of
  `log.txt`: the kind (libnx's `ThreadExceptionDesc`), the place as an
  offset into the `.nro` (`pc` and `lr`) and the address touched; the
  thread's stack and whether that address lies just below it (a stack
  run out); and the calls under it as far as the frame pointers go. Then
  it hands the crash on as libnx's own end does, so Atmosphère still
  writes its report (`sdmc:/atmosphere/crash_reports/`). The offsets are
  named by `aarch64-none-elf-addr2line -f -e
  build/switch/cyberworld-endless.elf 0xOFFSET` on the same version's
  build. The lines just before them are the last things the game did:
  online, each stage of a dropped link's tries
  (docs/online/square/dropped-link.md, Each try in the log).
- **Files**: a rename onto a taken name is refused there, as on the 3DS
  (`cw_rename`). Remote play's pipes (`tools/play.py`) and quit signals
  are not built.

## Testing on a Switch

Built and checked by CI and run here in an emulator; on a console, only
players have run it so far.

- **Ryubing** (the Ryujinx fork, its Linux build) runs the `.nro` with
  no keys or firmware: `Ryujinx --no-gui --root-data-dir DIR
  build/switch/cyberworld-endless.nro`, `DIR/sdcard/` the SD card (the
  ROM in `switch/cyberworld-endless/rom/`, `log.txt` beside it). A crash
  prints the guest's stack as offsets into the `.nro`, which
  `aarch64-none-elf-addr2line -f -e build/switch/cyberworld-endless.elf`
  names. The headless mode takes no scripted input: a local build whose
  `main` adds `--scene town` reaches a run.

The checks on a Switch with Atmosphère:

- **nxlink** sends the game over Wi-Fi, its output in the terminal: in
  the Homebrew Menu press Y (the netloader), then
  `docker run --rm --network host -v "$PWD":/src -w /src cyberworld-switch
  /opt/devkitpro/tools/bin/nxlink -a SWITCH-ADDRESS -s
  build/switch/cyberworld-endless.nro`, with `-- --scene emu --net-biome 0`
  and the game's other options after it.
- **ftpd** (or sys-ftpd) copies the `.nro` over and fetches `log.txt`.
- The first start: `log.txt`'s "switch:" line (a title's or an applet's
  memory, docked or handheld, the sockets up), the title, NEW GAME to the
  first layer, A on the button marked A, the picture docked and in the
  console's hands (and a dock or an undock while playing), HOME and
  closing it, then CONTINUE on the same layer.
- BN5's ROM beside BN6's: the title's "BN5 found", a layer of its areas;
  and the same with BN4's ("BN4 found").
- Online: the gate in Lan's HP reaches the Net Square, a trade, and a
  NetBattle; `--dev rollbench` says whether the pair's two GBAs run in a
  frame's time (docs/online/arena/rollback/new-3ds.md measured the New
  3DS's).
- The statistics: `--dev statscheck` sends one `game-dev-check` event
  (docs/devtools/statistics.md).
- `frame_log = on` in `settings.ini`: a line a second of the frames' times.
- The update (docs/engine/updates.md, The consoles), with the `.nro` in
  `sdmc:/switch/cyberworld-endless/` and an older release's version
  faked: `CYBERWORLD_UPDATE_FROM` cannot be set on a console, so a
  release build one version behind, started from the Homebrew Menu.
  `log.txt`'s `update:` lines (a newer version found), the title's
  `New vX.Y.Z`, Options' line, A, the percent, the game ending and the
  new version starting by itself (`update: ... in place` in the old
  log, the new version in the next); `NAME.nro.update` and `NAME.nro.old`
  gone. A start while the download runs, cut by HOME: the next start
  removes the half file.
