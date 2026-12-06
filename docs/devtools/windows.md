---
type: Tool
title: "The dev tools on Windows"
description: "On Windows `build.py` and the tools run as they are from the Windows Python, Docker Desktop running: builds and checks go through Docker as everywhere, and `tools/play.py`, `tools/cw.py`'s shot and play, the scenarios and the Square's tour start themselves again in the `cyberworld-tools` image, the ROM folder `CYBERWORLD_ROM_DIR` mounted read-only."
tags: [devtools, windows, docker]
generated: { by: claude-code/claude-opus-5-5, at: 2026-12-06T18:20:00Z }
---

# The dev tools on Windows

Every build and check runs in Docker images (`build.py`, the
[headless capture](headless-shot.md)), so a Windows machine with Docker
Desktop builds and tests the game as a Linux one does. What runs the game's
Linux build itself, a headless game kept between calls or played through a
course, cannot run on Windows' own Python: it needs the Linux binary,
pipes (`mkfifo`) and process groups. Those tools start themselves again in a
container (`tools/in_docker.py`), so the commands of AGENTS.md work from a
Windows shell as they are, with no wrapper and no hand-written `docker run`.

## Setting up

- Docker Desktop running (`docker info` answers); the engine is build.py's
  `desktop-linux` context.
- A worktree checked out with LF endings (`git config --worktree
  core.autocrlf false`, `core.eol lf`, then `git rm -q --cached -r . && git
  reset -q --hard`): CRLF breaks the generated headers.
- `CYBERWORLD_ROM_DIR` set to the folder of BN6's ROM (BN5's and BN4's
  beside it where a tool plays them). Python's `~` on Windows is the user's
  profile, so `~/.cache/mmbn-ref/roms` there serves too.

## What runs where

| Command | On Windows |
| --- | --- |
| `python build.py`, `host`, `linux`, `test`, `lint`, `shot`, `pacing` and the rest | As on Linux: the work in Docker, the container's user 1000:1000 (`build.py`'s `docker_user`, Windows having no uid). `build.py test`'s Python tests run on the Windows Python: `tests/test_add_to_steam.py` (`linux/steam/add-to-steam.py` reads `/proc`) and `tests/test_itch.py` (its fake `gh` is a `#!` script) say they are skipped there; CI runs both on Linux |
| `python tools/play.py start NAME`, `do`, `stop`, `replay` | In a container of the game's own, `cw-play-TREE-NAME` (TREE a hash of the worktree's path): `start` makes it where it is not running and leaves the game in it, `do` runs in it, `stop` removes it. `build.py linux` first, as everywhere |
| `python tools/cw.py shot`, `play` | The host binary built first where a source is newer (on Windows, through `build.py host`), then the call in a container; `play NAME` in the same container as `play.py`'s NAME, `--do stop` removing it. `--ref` is not here yet: its other build is a git worktree, which the container has no git for |
| `python tools/cw.py build`, `routes` | On Windows' Python, as on Linux |
| `python build.py scenarios`, `python tools/scenarios.py` | The host binary built first where stale, then the whole run in one container; `--jobs` as given |
| `python tools/square_tour.py` | In one container, the server and its three games beside each other there |
| `python tools/heap3ds.py` and the other tools that run `docker run` themselves | On Windows' Python, their containers' paths written with `/` (`in_docker.guest`) |

The container is `cyberworld-tools` (`docker/Dockerfile.tools`: the build
image with Pillow), built over `cyberworld-build` the first time a tool
needs it. The worktree is `/src` there and the ROM folder `/rom`
(read-only); the variables a tool reads (`CYBERWORLD_*`, `CW_*`, `SDL_*`)
are carried in, a path into the worktree as the container's, and what the
tools print with `/src/` comes back with the worktree's own path. Every
file they write stays in the worktree's `.build/`, as on Linux.

A game's container outlives a call on purpose; `docker ps --filter
name=cw-play-` lists those left running, and `tools/play.py stop NAME`
ends one. A Docker Desktop restart ends them all: the next `do` says the
game is not running, and a `start` begins it afresh from its saves.

## How it came

Until December 2026 every agent on the Windows machine wrote its own
wrapper for `build.py` (Windows' Python has no `os.getuid`) and ran the
scenarios and `tools/cw.py` through a long `docker run` by hand, and
[tools/heap3ds.py](3ds-heap.md) wrote its runs into the worktree's root
under names like `.build\heap3ds\bn6\s1` (a Windows path handed to the
container as `--data-dir`), reading their run logs from where they were
not, so its depth column said 0. [tools/play.py](play.md)'s start waited
five seconds for the game's pipes, which a start with three ROMs, or on a
busy machine, outlasts; it now waits for the pipes themselves.
