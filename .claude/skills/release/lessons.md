# Lessons from past releases

What went wrong or worked in releases 0.5.0 to 0.24.2, kept so it is not
learnt again. SKILL.md is the order; this is what bit on the way.

## Before the tag

- **List `dev`'s merges again right before tagging.** A PR merged while
  the release PR was in CI (#664, 0.22.0) was missing from the notes.
- **A feature makes a minor version**, even with no change to play
  (0.23.0: the owner questioned "hotfix" for a release with Discord's
  presence in it).
- **Shoot the notes' media before the tag, always.** Captures found real
  bugs in 0.6.0, 0.10.0, 0.12.0 and 0.24.2 (a merged fix that hid the PET
  label only while the field scrolled).
- **Re-shooting every screenshot drifts old recipes** to another moment
  (about 100 of them by 0.21.1; they are never retimed after their
  release): keep only re-shots that show the same moment, `git checkout`
  the rest. After `clips`, the `.webm` re-encodes differently every run.
- **Media agents**: one to three in worktrees, a 15-60 minute box each,
  report "section | file | alt text" and you write the notes (no
  three-way conflict there). Their `build.py` entries conflict only at
  the SCREENSHOTS/CLIPS tails and `tools/before_after.py`'s lists: keep
  both sides. Before/afters for a fix: `tools/before_after.py OLD --new X`
  with `--clips` for a walk, `PLAYS` for a fix's scenario steps, `--pick
  SHA:PATH,...` to lend an old build a dev switch.
- **Read each sub-session's last messages** before releasing its work: in
  0.24.2 the owner had reversed a merged fix inside its session.
- **The server's native builds** run in Release before publication.
  To rehearse them separately, use `gh workflow run server.yml --ref dev`
  (0.13.0's first tag failed on Windows).
- **Flatpak builds only in the release** (freedesktop's newer glibc and
  C23): before tagging, `gcc -std=gnu2x -D_GNU_SOURCE -fsyntax-only` over
  `src/` in the build image (mGBA's headers at `/opt/mgba/host/include`,
  `-Ibuild/host/gen`); a static `fdiv` clashed with math.h in 0.21.1.
- **`dev` can be green while `build.py lint` fails.** A push to `dev` runs
  the unit tests alone; pull requests and Release run lint too. #1457
  added two smells and merged over its own red run, so 0.30.1's tag would
  have failed. Run `python3 build.py lint` on the commit to be tagged.
- **Play the scenarios on a sanitizer build** of that commit. A write two
  bytes past a buffer ended every December run on PS5 (0.29.0 to 0.30.0,
  #1460), and Linux played on. `python3 -c "import build;
  build.build('asan')"` makes `build/asan/cyberworld`;
  `CYBERWORLD_CW_BIN` gives it to `tools/scenarios.py`, and
  `ASAN_OPTIONS=detect_leaks=0:log_path=FILE` keeps its findings. All of
  them take about 40 minutes.
- A wiki article is pictured without the wasm build:
  `python3 tools/site_wiki.py OUT`, `docs/screenshots` copied to
  `OUT/shots`, `python3 -m http.server` in OUT, a full-page screenshot.

## Main and the tag

- **`main` holding commits `dev` lacks** (a cherry-picked hotfix, the
  wiki's own commits): no fast-forward. Make a no-change merge commit,
  `git commit-tree dev^{tree} -p dev -p main`, after checking it equals
  `git merge-tree --write-tree` and that `main` has no file `dev` lacks
  (`LC_ALL=C comm`); push it to both and tag it.
- **A tag whose release never published can be moved** to the fixed
  `main` commit. Verify the release is still unpublished and the old tag
  hasn't moved. Pushing the corrected tag starts Release automatically.
  To retry an interrupted run with the tag already on the tip of `main`,
  use `gh workflow run release.yml --ref main -f tag=vX.Y.Z`.
- Flaky jobs seen: the iOS Simulator's check on a slow runner (look at the
  artifact's screenshot), the macOS server's asyncio timing test, macOS's
  `hdiutil verify` (EAGAIN). `gh run rerun ID --failed` after the run
  completes.
- **GitHub can be out of Macs** (0.30.0). The iOS job then ends as
  cancelled after 16 minutes, no step run ("The job was not acquired by
  Runner of type hosted"), and the Release and `main`'s CI fail with all
  else green. `gh run rerun ID --failed` on both keeps the finished
  builds. A job that still waits while a later one got its Mac is stuck:
  `gh run cancel ID`, then the rerun, which started in seconds. The
  Release first: Pages goes out with `main`'s CI and names the new version
  before its files are there.
- A background watch reports the exit status of its last command, so an
  `echo` after `gh run watch` turns a failed run into a 0: keep `rc=$?`
  and end with `exit $rc`.
- `git fetch --tags` fails here, as the nightly's tag moves ("would
  clobber existing tag"), and whatever follows its `&&` is skipped:
  `git fetch origin refs/tags/vX.Y.Z:refs/tags/vX.Y.Z`.
- "Closes #N" fires only on `main`, the default branch: issues closed by
  PRs into `dev` are closed by hand or by the owner's watchdog.

## After the tag

- Download assets into a new, literally named folder with `gh release
  download --clobber -D DIR`: a line with `rm -rf $VAR` or `cd X && rm -f
  *` is refused by the safety check. The sums file is `SHA256SUMS.txt`;
  `gh release view --json assets` gives each asset's `digest` too.
- The Linux files play without a screen as the host build does, so
  `debian:bookworm` can show more than that they start: `dpkg -i` the
  .deb, unpack the tar.gz, run the AppImage with
  `APPIMAGE_EXTRACT_AND_RUN=1`, each with `--headless --rom-dir /rom
  --data-dir D --scene title --frames 90 --shot 80:/out/title.bmp`, and
  with `--scene emu --seed 5 --run-depth 3 --frames 1300 --shot
  1200:/out/layer.bmp`. The title names the version, and the three
  packages draw the same frames.
- itch.io: new channels need `push --hidden` once, then their names and
  positions on the edit page; itch attaches every updated upload to a new
  devlog, keep only "Play in the browser X.Y.Z". A first Save by ref may
  not save: a real click on the bottom Save, then curl the live page. A
  devlog's HTML and the cover go in through an injected file input, not
  pasted through the context (docs/project/owners-chrome.md). `butler`
  may be missing from `.build/butler/`; its login in `~/.config/itch`
  survives.
- Discord's **Publish** on the release's post does not answer a scripted
  press or the extension's click: leave that click to the owner.
- The PS5 catalog: a branch on the owner's fork, the record written
  through the contents API, `gh pr create -R darkxex/ps5-homebrew-catalog`
  (GitHub's fork button did not answer in Chrome).
- In a shell heredoc that holds markdown, quote the marker (`<<'EOF'`):
  unquoted, its backticks run as commands.
