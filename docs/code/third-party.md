---
type: Code Map
title: "Others' code"
description: "What `third_party/` holds: libraries kept as their authors released them (Monocypher for saves sent by a code, minih264 for recording battle videos and h264bsd for playing them), how each is built apart from the game's warnings and lint, and how one is checked and updated."
tags: [code]
generated: { by: codex/gpt-6.3-astra, at: 2026-12-21T20:00:16Z }
---

# Others' code

`third_party/` holds code the project did not write, kept byte for byte
as its authors released it, so an update is a copy and a diff against
their release. The game's rules for its own code (the warnings, `build.py
lint`'s smells, layers, dead functions and analyzer) are not held to it:
the Makefile builds it from `THIRD_SRCS` with the game's flags but none
of its warnings, its headers as the system's (`-isystem`), and Android's
`CMakeLists.txt` as a library of its own; lint reads `src/` alone.

| Path | Contents |
| --- | --- |
| `third_party/monocypher/` | [Monocypher](https://monocypher.org) 4.0.2 (`monocypher.c`, `monocypher.h`, `LICENCE.md`: CC0-1.0 or BSD-2-Clause, the project's choice the CC0), a small audited cryptography library in one C file, no allocation of its own. Used by `src/online/transfer_box.c` alone: Argon2id and XChaCha20-Poly1305 for saves sent by a code ([Portable saves](../engine/saves.md), Sending by code). The release tarball's SHA-256, the same from GitHub's release and from monocypher.org: `38d07179738c0c90677dba3ceb7a7b8496bcfea758ba1a53e803fed30ae0879c` |
| `third_party/minih264/` | [minih264](https://github.com/lieff/minih264/tree/5d2b0058143ae225a7eb9664bba1f7324ab4a098) at `5d2b0058143ae225a7eb9664bba1f7324ab4a098` (`minih264e.h` and `LICENSE`, CC0-1.0). The header from the checkout and the raw file have SHA-256 `2e1741fd7eebd067d44410d089f7616f7283766fe79304d202a6ee94a4f7d365`. The project's `encode.c` builds the implementation once. [Saving a battle clip](../engine/emulation/battle-clips.md) uses it on request. Check the movie and its sound with the `battle-clip` scenarios. |
| `third_party/h264bsd/` | [h264bsd](https://github.com/oneam/h264bsd/tree/42bcb5d753ad86d84903354bf3c68423c28adb7b) at `42bcb5d753ad86d84903354bf3c68423c28adb7b`. The C sources and headers under `src/` match the same files from the GitHub archive (SHA-256 `fae8563cc3d7980d23facbd781daa4dec737e8a78785967c4f9f5ffcaf922d32`). The decoder’s Apache-2.0 and MIT notices in `LICENSE.md` and the full `Apache-2.0.txt` travel in each build that plays [saved clips](../engine/emulation/battle-clips.md#watching-a-saved-clip). Check both thumbnails and playback with the `battle-clip` scenarios. |

To update one: its release fetched from two of its own places and their
hashes compared, the files copied over unchanged, the row's version and
hash set, and the tests that pin what it makes run (for Monocypher,
`tests/test_transfer_code.c`'s pinned key: a change there breaks every
transfer between builds before it and after).

## Input artwork

`third_party/kenney-input/` holds 17 selected SVG sources from
[Kenney Input Prompts](https://kenney.nl/assets/input-prompts) 1.5A
([CC0](https://creativecommons.org/publicdomain/zero/1.0/)). The owner
provided the pack. The key, shoulder and face button drawings guide
the two pixel sizes in `src/core/controls_glyph.c`. See
[device glyphs](../engine/ui.md#device-glyphs) for where each appears.
