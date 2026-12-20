---
type: Feature
title: "The game's own updates"
description: "How the game learns a newer version is out and, where it can, puts it in place itself: the release's update.json, the look at each start (on by default, Options' Updates line switches it off), the title's note and Options' update line, each system's way (the AppImage over itself, the Windows installer run silently, the PortMaster launcher after the game, Android's installer, the Switch's .nro and the 3DS's .3dsx swapped as the game ends, the download page, the itch app, the releases page or store on the 3DS's CIA, the Vita and the PS5), the checks before a file is placed, the roots the consoles carry for GitHub, and what other systems are to get."
tags: [engine, updates, platforms]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-20T01:27:13Z }
---

# The game's own updates

Before 0.22.0 a player learned of a new version from the releases page
and downloaded it by hand, but on iOS (SideStore's source), the PS5
(Prospero Store), the AppImage with an updater of its own (Gear Lever,
AppImageUpdate) and a copy installed through the itch app. The owner
asked for updates with no to minimal friction, and chose (14 November
2026) that the game looks for them by default, with a switch to turn it
off. The game now looks at each start and, where the system lets it,
updates itself with one press. The research behind the choices, each
system's channels and stores, is summed up under [What comes
next](#what-comes-next).

## What the player sees

- **The update box**, once a version: the first time the title's menu
  shows after a newer version is found, the box opens over it
  (`src/core/options_news.c`), the release's notes as GitHub's page has
  them, a page at a time. Its cover holds the notes' tagline and
  summary, then each entry has a page: its section's name in small
  capitals and the page's number between the PET's arrows over BN6's
  list window, the heading in the bold letters, the paragraphs and
  points (the PET's gold arrow before each) in the list's thin ones.
  An entry's first picture stands under its heading at half the game's
  scale, each of its pixels the mean of four of the capture's; SELECT
  shows it whole, at the game's own 240x160, and any button goes back.
  Left and Right (or L and R) turn the pages, Up and Down scroll a long
  one, its scroll bar beside it. Under the window two buttons say what
  they do, each with its key, where a Yes and No said nothing of it:
  **A: Update now** (NaviCust's green RUN!) and **B: Later**; **A:
  Download** for the Linux `.deb`, **A: Open site** for the browser,
  **A: QR code** where it comes from the releases page (a handheld with no
  browser: the 3DS's CIA, the Vita, a PortMaster handheld without
  python3), which shows that release's page on GitHub as a QR code for a
  phone, whole over the box as a picture is, three pixels a module, any
  button back (until 16 November 2026 an **A: OK** that closed the box as
  Later did, which left the owner on his Nova with nothing to do); where
  the game can do nothing else (the itch app's copy, Prospero Store) the
  line says where it comes from beside **A: OK**.
  It takes no press for half a second, so an A mashed through the menu
  is no update. Later is remembered for that version
  (`settings.ini`'s `update_offered`): the box does not come back.
- **The title**, after: a compact BN6 `NEW` badge sits beside `OPTIONS`
  in the title's menu (`src/scenes/title_menu.c`) once a newer version
  is found, keeping the bottom corners clear of extra lines.
- **Options**, opened on the title: the Game page's first line is
  `Update to 0.22.0`, and the first opening after the find puts the
  cursor on it. A opens the box again.
- **After the press**, the same box shows the download's percentage
  and a bar. Hide leaves the percentage on the Options line. A brings
  back the progress or retries a failure. The box distinguishes a
  failed transfer, a file it could not write and a failed check, with
  Retry beside Close. A, Start and a tap take the same action.
- **Open site** keeps the box up. SDL can report that it passed the
  request to the desktop even when no browser window shows. Both that
  screen and a refusal offer SELECT to copy the version's GitHub link
  and a QR code for the same page. Back returns to the notes. On the
  0.24.1 Debian build, Download asked for a web page and closed the
  box whatever the result.
- **The next start, after an update.** As the download is handed over
  (READY for a self-update, or the desktop taking the checked `.deb`)
  its version goes into `settings.ini` as `update_pending`. The next
  start reads it with the rest of the updater's lines and clears it: a
  build of that version or newer means it went in, and the title's
  note box (where "BN5 found" is said, after it where both are) says
  `Updated to v0.22.2` for three seconds, once; an older one means it
  did not (the installer, the launcher's `update.py` or the swap
  failed, Android's prompt was turned down), and the box says `v0.22.2
  was not installed`, the update box opens over the menu again though
  Later was said, and Options' line says why (`Not installed last
  time`). Before this the only sign was the version under the logo, and
  a failure the old launcher left in `update.log` was not seen at all.
  The note box is the title's own (`cinema_note_box`): the line beside
  the version runs into the keyboard's centred `ENTER` hint.

The notes come in update.json's `changes`, written by
`tools/update_manifest.py` from the release's players' notes
(`docs/releases/vX.Y.Z.md`: the `<h2>` tagline, the summary under it, the
`##` sections, the `###` entries, their paragraphs and points; the
rules and tables are left to GitHub) or, for a release without notes,
its CHANGELOG section, an entry a page. Past 40 KB they stop at a
heading, a last line naming the releases page; the game keeps 48 KB.

## The pictures

Each entry's first picture, taken from its notes by the same tool, goes
into `update-pictures.bin`, a file of the release's that update.json
names under `pictures` with its size and SHA-256, an `@N WxH` line under
the entry's heading marking it in the notes (so the page keeps its room
before the picture comes). A capture at 2x or 3x comes back to the
game's own pixels; a wider one (the before-and-after strips) is scaled to
fit 240x160; each is kept to 256 colours, its pixels packed in the GBA's
LZ77, which the game's own `lz77_decompress` unpacks (`rom.c`). 0.21.0's
twenty pictures came to 163 KB; the tool stops at 1 MB. The pictures are
whole frames of the game, as the release's page on GitHub shows them.

`src/update/update_pictures.c` fetches the file on a thread of its own,
right after the look where the title's box is due that start, else when
the box is opened from Options, checks it whole, and keeps it packed; the
box unpacks the shown page's picture into two textures (whole, and at
half scale) as the page turns. Android, whose look is Java's, the
browser, and the 3DS, whose heap is short, fetch none: their pages leave
no room for them.
- **Updates** on the same page, `On` or `Off`, kept in `settings.ini`
  (`updates = off`). Off forgets what was found and stops a download.

The line is shown on the title alone, never in a run's PET: the update
ends the game, and on the title the run waits at its checkpoint. A run
saved by the build before continues in the new one ([Portable
saves](saves.md) and `upgrade_run()` read older formats;
[the old checkpoint test](../devtools/old-checkpoint.md) proves the last
two releases' runs go on before each release).

## The release's update.json

`tools/update_manifest.py` writes it in the release workflow
(`.github/workflows/release.yml`, Update manifest) from the release's own
files, and the release carries it beside them, so

    https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases/latest/download/update.json

is always the newest release's. It holds the version and, under a key
per file (`appimage`, `deb`, `windows-setup`, `macos`, `android`, `switch`,
`3ds-3dsx` and the rest), the file's address at the release's tag, its
size and its SHA-256. A release's address is GitHub's download redirect,
not its API, which limits a machine to 60 calls an hour.
`src/update/update_manifest.c` reads it by its keys' places (the file is
the project's own) and compares versions part by part; the unit tests
read the tool's own output (`tests/test_update.c`).

## The New 3DS UniStore

With both 3DS files present, the same tool writes
`cyberworld-endless.unistore` alongside `update.json`. The release workflow
checksums and publishes both. The store follows
[Universal-Updater's format](https://github.com/Universal-Team/Universal-Updater/wiki/UniStore-example)
(version 4). Its refresh address follows GitHub's latest release. Its
revision counts minutes since the Unix epoch, and the entry shows the
same UTC minute. Both download addresses come from the manifest at the
tag shown in the entry, even if a newer release arrives during an install.

[Universal-Updater](https://universal-team.net/projects/universal-updater)
installs the CIA after the game closes. It stages the CIA in its own
directory on the SD card and deletes that download after installation.
Its other choice writes the named `.3dsx` to the player's configured
`%3DSX%` directory. The [in-game swap](#the-consoles) follows the actual
path of the running `.3dsx`. See [the player's guide](../GUIDE.md#on-a-new-3ds)
for the one-time setup. A listing in Universal-DB is a separate submission.

## The look

`src/update/update.c`. The title's first frame (or Options', on a start
that skips the title) settles what the copy is and starts the look on a
thread of its own: one GET of update.json, through the statistics' own
HTTP client (`src/analytics/analytics_http.c`: libcurl on Linux and the
PortMaster handhelds, WinHTTP on Windows, libcurl linked in on the
Switch, the New 3DS, the Vita and the PS5, [The consoles](#the-consoles);
on Android `HttpURLConnection` in the app's Java, [below](#android)),
its User-Agent `CyberworldEndless/VERSION` and nothing else sent. A newer
version sets the state the title and Options read. Nothing looks where:

- the build is not a release's (`dev`, `0.21.1-4-gabc123`, [the
  nightly](nightly.md)'s `0.25.0+37.gabc1234.nightly`): only a tag's
  build has a version to compare;
- the game runs headless (captures, playtests, CI);
- `updates = off`;
- the system has none of the ways below yet (macOS, iOS, the PS4 and
  the browser, [What comes next](#what-comes-next)), or no HTTP client (a
  3DS build made without devkitPro's libcurl).

A developer points it elsewhere with `CYBERWORLD_UPDATE_URL` (another
update.json, any build, headless too) and `CYBERWORLD_UPDATE_FROM` (the
version the build counts as); a local `python3 -m http.server` with a
made-up update.json and file tests the whole way, as this page's first
check did. Android's app takes both as `GameActivity`'s string extras
([below](#android)). Other test settings cover specific installations.
`CYBERWORLD_UPDATE_WAY=releases` (the copy updated from the releases
page, the box's QR code with it), `CYBERWORLD_UPDATE_WAY=deb` (the
Linux package, with a test manifest) and `CYBERWORLD_UPDATE_PENDING=VERSION`
(as if `settings.ini`'s `update_pending` said so, left as it is) are in
[the update scenarios](../devtools/scenarios.md). A headless game never
starts a browser or package installer.

## Each copy's way

`src/update/update_install.c` decides once, at the look:

| The copy | Its way | A on the line |
| --- | --- | --- |
| The AppImage, its folder writable | Installs itself (`appimage`) | Downloads `NAME.AppImage.update` beside it, checks it, renames it over the AppImage (the running one keeps its file), and as the game exits starts the new one in the same process with the game's own arguments: Steam and any launcher that waits go on waiting, its shortcut's path unchanged |
| Windows, the installer's copy (the .exe in the folder the installer wrote under `HKCU\Software\<app id>`) | Installs itself (`windows-setup`) | Downloads the new installer to `%TEMP%`, checks it, and as the game exits runs it with `/S /RUN`: per user, so no administrator's prompt, and a file the game downloads itself carries no Mark of the Web, so no SmartScreen. The installer waits up to ten seconds for the old .exe to be free, installs over it and starts the game (`windows/installer.nsi`) |
| Installed by the itch app (`.itch/` beside it) | The itch app's | Nothing: the itch app updates it on its own |
| Started by RecompLauncher (`RECOMPLAUNCHER=1`, any desktop copy) | None: no look, no Updates line | Nothing: the launcher installs every release over the game's folder ([RecompLauncher](recomplauncher.md)) |
| The Linux `.deb` | The desktop's package installer (`deb`) | Downloads and checks the package, then asks the desktop to open it. The player approves the upgrade there and restarts the game |
| The Flatpak, the tar.gz's folder, Windows' zip, or a release missing this copy's file | The download page | Asks the browser to open the project's download page and keeps the release link and QR code available |
| A PortMaster handheld whose launcher gives an update folder (`CYBERWORLD_UPDATE_DIR`: the 0.22.0 launcher on, with python3) | Installs itself (`portmaster`) | Downloads the port's zip into `ports/.cyberworld-update/`, checks it and writes `ready.txt` with its version; as the game ends, the launcher shows PortMaster's "keep the device on" message and runs `update.py` (below) |
| A PortMaster handheld whose launcher is older than 0.22.0's (a folder copied over by hand keeps the launcher beside it), with python3 and `update.py` in the game's folder | Installs itself (`portmaster`) | Makes the update folder itself and downloads the port's zip there; as the game ends it becomes `update.py apply` (the launcher waits on it as on the game, its lines in `update.log`), which puts the new folder and launcher in place: the game closes, and the player starts the new version from the ports' list, the 0.22.0 launcher from then on ([below](#the-portmaster-port)) |
| A PortMaster handheld without python3 | The releases page | Nothing: the note names the releases page, where the port came from |
| Android's app (the release's APK however it came: the browser, Obtainium, `adb`) | Installs itself (`android`) | Downloads the new APK into the app's cache, checks it and hands it to Android's installer while the game waits on the title. From Android 12 on, once the player has let the game install apps, Android puts it in place without a tap; before that, or the first time, Android's own prompt comes up over the game. Android ends the game as it replaces the app, and the player opens the new version from its icon ([below](#android)) |
| The Switch's `.nro`, started from the Homebrew Menu | Installs itself (`switch`) | Downloads `NAME.nro.update` beside it, checks it, and as the game ends swaps it in and has the Homebrew Menu's loader start it ([The consoles](#the-consoles)) |
| The New 3DS's `.3dsx`, started from the Homebrew Launcher | Installs itself (`3ds-3dsx`) | Downloads `NAME.3dsx.update` beside it, checks it, and as the game ends swaps it in: the Homebrew Launcher comes back, and the player starts the new version there (the note says so) |
| The New 3DS's CIA | The releases page | A shows the page's QR code for a phone. After closing the game the player can use [the UniStore](#the-new-3ds-unistore) or FBI |
| A copy sent by nxlink or 3dslink | The releases page | A shows the release page's QR code for a phone |
| The Vita's VPK | The releases page | Nothing: the note names the releases page, from which VitaShell installs it |
| The PS5's app | Its store (Prospero Store) | Nothing: the note names Prospero Store, whose listing follows the releases, and the releases page |

A download is placed only whole: its size the manifest's and its SHA-256
the manifest's, over TLS from GitHub. A failed one is removed. For a
self-update outside Android, the game ends the frame after the file is in
place (`update_tick` sets the platform's quit, so the run, the settings
and the statistics end as at any quit). The exit handler starts the new
version where the system allows it.

## The Linux Debian package

`build.py`'s `deb()` installs the binary at
`/usr/lib/cyberworld-endless/cyberworld-endless`. Only that executable
takes this path, even on a desktop with several copies installed. The
AppImage, Flatpak, itch app and RecompLauncher keep their own routes.
Through 0.28.0 the release's `update.json` omitted the `deb` entry. If the
entry is absent or incomplete, the box offers Open site.

`update_install.c` uses the desktop's Downloads folder, as SAVES does.
The worker writes a private temporary file there. After the size and
hash checks it renames the file to `cyberworld-endless-VERSION.deb`,
adding a number on a collision. The game never replaces a previous
download or writes to the installation in `/usr`.

DOWNLOADED keeps the game open. While the box is up it asks the desktop
once to open the file. Hide leaves it in Downloads. In either case the
box shows the name and **Open .deb** can open it again. If it moved or
changed, the box offers a fresh download. Only a request the desktop
accepts sets `update_pending`. The next start compares versions as for
the other installers.

## Android

Android has no HTTP client of the game's, so the app's Java does the
work (`android/.../Updater.java`, called from the game's thread through
`src/update/update_android.c` and polled each frame): `HttpURLConnection`
on a thread of its own fetches update.json for the C to read as on every
system, and on A the APK under the `android` key, its size and SHA-256
taken as it comes in. A checked APK is written into a `PackageInstaller`
session and committed with `USER_ACTION_NOT_REQUIRED`, which the app may
ask for as it holds `UPDATE_PACKAGES_WITHOUT_USER_ACTION` and updates
itself; `REQUEST_INSTALL_PACKAGES` lets it install at all.

- **Without a tap**, from Android 12 on (the app targets SDK 35, which
  Android 12 to 16 accept), once the player has allowed installs from
  the game in Android's settings ("Install unknown apps"). Android ends
  the game about a second after the session is committed, so the line
  shows its note (`Android installs it and closes the game. Then open it
  again`) for two and a half seconds first.
- **Android's prompt** where it wants the player's word all the same:
  the first update, which leads through that setting, and every update
  before Android 12. The installer's answer comes to a receiver of the
  game's (`STATUS_PENDING_USER_ACTION`), which shows the prompt over the
  game; a no to it, or any failure, sets the line to `Failed`, and A
  installs the APK already checked again without downloading it anew.
- **The new version**: Android force-stops the game as it replaces the
  app (on the title the run waits at its checkpoint, and the settings
  are written as they change), then tells the new version
  `MY_PACKAGE_REPLACED`. From Android 10 on an app may not open itself
  from the background: on Android 14 in the emulator the system refused
  it (`Background activity launch blocked`, `BAL_BLOCK`), so the player
  opens the game from its icon. Up to Android 9 `UpdateReceiver` opens
  it where the game itself started the update (a mark in the app's
  files, ten minutes at most); that version was not tried, the
  emulator's image being Android 14's.

Every release is signed with the one key ([android/README.md](../../android/README.md),
Signing), so the update keeps the app's files and the saves; an APK
signed otherwise (a build of one's own) is refused by Android and the
line fails. The next start removes the APK and any session an earlier
one left. A developer points the look elsewhere with the extras, on the
`adb` shell's root (the activity is not exported):

    adb root
    adb reverse tcp:8000 tcp:8000
    adb shell am start -n io.github.saschb2b.cyberworldendless/.GameActivity \
      --es CYBERWORLD_UPDATE_URL http://127.0.0.1:8000/update.json

Plain HTTP reaches this device itself alone (`127.0.0.1`, `localhost`:
`res/xml/network_security_config.xml`), which `adb reverse` carries to
the computer's server.

## The consoles

The Switch, the New 3DS, the Vita and the PS5 look as the computers do,
through the libcurl each links in (the Switch's devkitPro 7.69 on the
console's own TLS, the 3DS's 8.4 on mbedTLS, the Vita's and the PS5's on
OpenSSL); the PS4's build has no HTTP client and does not look.

**The roots.** None of them has a store of its own the game can count on
(the 3DS and the Vita have none, the Switch's knows ISRG Root X1 from its
10.1.0 on), so the game carries the roots its requests end at
(`src/analytics/analytics_roots.c`): Let's Encrypt's for the statistics
and the Net Square, and for the updater's GETs GitHub's too. On 14
November 2026 `releases/latest/download/` answered from github.com with
a Sectigo chain (Sectigo Public Server Authentication CA DV E36 under
Root E46 for ECDSA, DV R36 under Root R46 for RSA, each root
cross-signed by USERTrust's ECC and RSA roots), and the release-assets
host it sends on to with Let's Encrypt's (YR1 under Root YR, under ISRG
Root X1). The game carries USERTrust ECC and RSA, Sectigo's E46 and R46
themselves (for the day the cross-signatures go) and DigiCert Global
Root G2 (the assets host's before Let's Encrypt), as Mozilla's root
store has them; a curl given those roots alone fetched a release's
`.3dsx` and `.nro` over both chains, and one given Let's Encrypt's alone
refused github.com (curl's 60). The Switch's TLS context takes them a
certificate at a time, in curl's SSL context callback (its 7.69 has no
`CAINFO_BLOB`); the others take the whole blob.

**The swap** (`src/update/update_swap.c`, its unit test in
`tests/test_update.c`). The file the game runs from is its loader's
`argv[0]` (`sdmc:/switch/cyberworld-endless.nro`, as the Homebrew Menu
and Launcher pass it), where it is a file on the SD card with the right
extension; a copy 3dslink sent (`3dslink:/`), a CIA (`envIsHomebrew()`
false) or one without a name is updated from the releases page. The
download goes beside it as `NAME.update`, which neither menu lists, and
is never written over the running file. Once the game has ended (the
updater's exit handler, after the run, the settings and the statistics
have ended as at any quit), the old file is set aside as `NAME.old`, the
new one renamed to its name (a FAT card renames nothing over a file that
is there) and the old one removed; where the rename fails, the old one is
put back. Nothing holds the old file then: the loader read it whole, and
the game mounts no RomFS from it. This is aio-switch-updater's hand-off
without its forwarder, which that app needs because its RomFS keeps its
`.nro` open. The next start removes what a cut-short update left: a
half download, and an old file set aside where a new one stands in its
name. A power cut between the two renames leaves `NAME.old` and no
`NAME`, which the menus do not list: the one way the swap can lose the
game, for the moment of two renames.

**Starting it.** On the Switch the game then asks the Homebrew Menu's
loader to start the new file as it exits (`envSetNextLoad`, the path its
own `argv[0]`, as aio-switch-updater's forwarder does), so the new
version comes up without a press. The 3DS's Homebrew Launcher has no
such call for a `.3dsx`: the game ends, the Launcher comes back, and the
player starts it again (Options' notes say the game closes, and while it
downloads, that it is to be started again).

**The 3DS's memory.** The download is written to the SD card as it comes
(curl's 16 KB at a time), never held whole. The 0.28.1 `.3dsx` is 5.4 MB,
and the heap holds the emulator's ROM copies ([The 3DS's
memory](emulation/3ds-memory.md)). The look and the download take the
network for their GET alone (`network_3ds_begin`, the sockets' megabyte
given back after), so a player who said no to the statistics has it
only while the updater asks; the thread is the statistics' kind (128 KB
of stack, the lowest priority on the game's core), joined on the title's
or Options' next frame once it is done, its stack back to the heap, and
before the game ends at the latest (a 3DS app that ends with a thread
alive takes the HOME Menu down). A look that outlasts the title (START
pressed within its first seconds) keeps its 128 KB until the game ends,
or until Options is opened. All of it is the title's: the update's line
shows there alone, before a run's layers raise the heap to the peak
`tools/heap3ds.py` measures, so the download adds nothing to that peak.

**The Vita and the PS5** look and say so on the title and in Options;
A does nothing there. The Vita's VPK is installed by VitaShell from the
releases page; the PS5's app comes from Prospero Store, whose listing
follows the releases (`ps5/README.md`), or from the
releases page by hand.

## The PortMaster port

A port's launcher cannot be replaced while it runs, and the game's own
folder holds the player's files too (`--data-dir "$GAMEDIR"`: the saves,
`settings.ini`, `rom/`), so the port updates the way Dungeons of Infinity
and Beyond's port does (the owner's other project, its
`installer/updater.py`): the game only downloads, and the launcher puts
the new version in place once the game has ended
(`port/Cyberworld Endless.sh`, `port/update.py`, shipped in the port's
folder):

1. At its start the launcher undoes an update cut short: where the
   update folder holds `transaction.json`, the copy of `update.py` there
   puts the previous folder and launcher back.
2. Where python3 is there it gives the game `CYBERWORLD_UPDATE_DIR`, the
   update folder beside the game's (`ports/.cyberworld-update`); without
   it the game names the releases page instead (an older launcher's
   game makes the folder itself, below).
3. After the game, a `ready.txt` there means a checked download:
   `update.py apply` copies the game's folder to a stage, unpacks the
   zip's files over the copy (the player's files kept where the zip has
   none), refuses a zip that holds anything but the launcher and
   `cyberworld/` (a path out of it, a link, more than 256 MB), checks
   the space first, and only then swaps: a journal written, the old
   folder and launcher aside, the new ones in their names, the journal
   removed, the update folder with them. Exit 10 starts the launcher
   anew, the new version; a failure puts the old one back, says so in
   PortMaster's error box and starts it.

A launcher older than 0.22.0's gives the game no update folder and
runs nothing after it: a player who copied the new `cyberworld/` folder
over by hand kept the launcher beside it, and before 16 November 2026
the update box then offered only **A: OK** and the releases page (the
owner's Retroid Nova, 0.22.0 to 0.22.1). Where no
`CYBERWORLD_UPDATE_DIR` comes, the game now looks for what the launcher
would have given (`src/update/update_port.c`): `update.py` in its own
folder, python3 on the PATH, and the launcher that started it, the
absolute `.sh` among its shell's arguments (`/proc/PPID/cmdline`:
`/bin/bash`, then the launcher's path) in the folder that holds the
game's, links followed (ROCKNIX's `/roms` is `/storage/roms`). With all
three it makes the update folder itself, as the launcher would, and
downloads there; as it exits, after its own end, it becomes `update.py
apply --game-dir ... --launcher ...` (`execv`, so the old launcher
waits on it as on the game), its lines in `update.log`. The new folder
and the 0.22.0 launcher are put in place, the old launcher's
`pm_finish` brings back the ports' list, and the player starts the new
version there; the note says the game closes. No PortMaster message
shows while it runs (a second or two on the Nova), and an update cut
short between the swap's first two renames is not undone at the next
start, the old launcher having no step for it; the 0.22.0 launcher it
leaves has. A test launcher beside another folder (`tools/device_run.py`'s
`zz-cwtest.sh`, its data in `/tmp`) is no launcher of the game's folder:
that copy names the releases page.

A `ready.txt` the launcher did not act on right away (a crash) is stale:
the next start removes it with its zip.
`tests/test_port_update.py` runs `update.py` on made-up ports folders.

## What comes next

Researched on 14 November 2026 for the owner; each a change of its own.

- **Android**: built ([above](#android)). Obtainium's link on the
  download page for those who use it.
- **macOS**: the app bundle swapped by the game itself (NSURLSession,
  `hdiutil`); a file the app downloads carries no quarantine, so only the
  first install meets Gatekeeper (to be confirmed on a Mac). Sparkle 2
  is the heavier alternative; Homebrew no longer serves unsigned casks.
- **The 3DS's CIA and the Vita's VPK**: an installed title cannot replace
  its own files. The CIA through the AM service (FBI's way), the VPK
  through the system's promoter (VitaDB Downloader's way), each a device
  check of its own first; until then both name the releases page.
- **The 3DS's .3dsx started again by itself**: Luma3DS's Homebrew
  Launcher loader (`hb:ldr`) can be given a target before a chainload to
  the title the game runs in; to be tried on a New 3DS before it is
  relied on.
- **Stores that follow GitHub's releases by themselves**, a listing each
  and no work per release: Universal-DB (the 3DS's Universal-Updater),
  the Homebrew App Store (the Switch), NeoVitaDB (the Vita; VitaDB's own
  list is down). Universal-DB and Flathub ask for AI use to be declared:
  the owner's call. PortMaster-New's GUI marks a listed port's updates;
  a pull request per release. The PS5's Prospero Store already follows
  the releases.
- **The Flatpak**: a repository of the project's own on GitHub Pages,
  the bundle built with its address so Discover updates it, rather than
  Flathub, whose trademark rule would likely mean a new name.
- **The itch app**: one upload a platform, or it asks the player to
  choose at each update; `linux` and `linux-flatpak` may both be tagged
  Linux (to be checked, [the itch.io page](../project/itch.md)).
