/* What a small handheld leaves out, all of it in this one place.
 *
 * The owner's rule of 23 December 2026: no handheld is dropped for being
 * old or small. It gets the whole game, every area, fight, Navi, chip,
 * story and screen, and makes its room with fluff: effects, ornaments,
 * copies kept to save a wait, at most a mini-game nothing else hangs on.
 *
 * So the code asks for what is left out (LEAN_FEW_SPARKS), never for the
 * machine. On every other build each of these is 0 and the code compiles
 * as if the gate were not there. A new feature that costs memory or time
 * takes the gate it belongs to, or a line of its own with what it saves.
 * What a machine cannot do at all (no rumble, no second core) stays where
 * it is asked. docs/engine/emulation/small-handhelds.md has the rule, the
 * PSP's budget and the check that holds it. */
#ifndef CW_LEAN_H
#define CW_LEAN_H

/* How small: 2 the PSP (51 MB for the program and all it holds, one core
 * at 333 MHz), 1 the New 3DS (96 MB of heap), 0 every other machine.
 * CW_HEAP_PSP and CW_HEAP_3DS put a computer under the same rules
 * (tools/heap3ds.py). */
#if defined(__PSP__) || defined(CW_HEAP_PSP)
#define LEAN_LEVEL 2
#elif defined(__3DS__) || defined(CW_HEAP_3DS)
#define LEAN_LEVEL 1
#else
#define LEAN_LEVEL 0
#endif

/* ---- effects ---- */

/* half the motes, bubbles, streaks and light bands of the garden's games
 * and the Virus evolutions, and a guardian's shadow in two steps */
#define LEAN_FEW_SPARKS (LEAN_LEVEL >= 1)

/* a Glitch layer turns between two looks, not three (each is an area
 * learned as the layer begins, a second on a New 3DS) */
#define LEAN_TWO_LOOKS (LEAN_LEVEL >= 1)

/* a Glitch layer's cuts, pulse and circuit on its floor and sky as they
 * are, no darkness, echo or falling data over the rest (glitch_sparse.c) */
#define LEAN_SPARSE_GLITCH (LEAN_LEVEL >= 1)

/* the way into the Net in blocks of four pixels, half as many of MegaMan
 * trailing behind him; and in Dr. Hikari's scenes a room's light worked
 * out once for eight, a torn display's rows shown twice */
#define LEAN_COARSE_LIGHT (LEAN_LEVEL >= 1)

/* fewer areas to fall past, there and at the short net's end, and none of
 * their pictures kept at half its size as well */
#define LEAN_FEW_AREAS_SEEN (LEAN_LEVEL >= 2)

/* BN5's songs and sounds from BN6's own sound engine, which has every one
 * of them, and not from the DS's as well: 1.8 MB, 2.4 to 3.5 ms a frame */
#define LEAN_NO_DS_SOUND (LEAN_LEVEL >= 2)

/* ---- the same thing from elsewhere ---- */

/* the opening on Lan's TV read from the memory stick as it plays
 * (nt-warrior.ctv beside the EBOOT), not held in the program: 408 KB */
#define LEAN_FILM_FROM_CARD (LEAN_LEVEL >= 2)

/* ---- copies that save a wait ---- */

/* one area's learned maps at a time (some 2 MB), learned again on a return */
#define LEAN_ONE_AREA (LEAN_LEVEL >= 1)

/* no town kept between visits */
#define LEAN_NO_TOWN_KEPT (LEAN_LEVEL >= 2)

/* smaller tables of answers and of decoded tiles, asked again where one
 * does not fit: 1 MB as a map is made, 200 KB always */
#define LEAN_SMALL_TABLES (LEAN_LEVEL >= 2)

/* ---- a developer's checks ---- */

/* the bytes each installer writes are not kept to find two of them over
 * each other's: half a second of every start and 64 KB. The other builds
 * keep them, with the same ROMs and the same installers */
#define LEAN_NO_CLAIMS (LEAN_LEVEL >= 2)

/* ---- what only the network needs ---- */

/* the installs' record, which the Arena's cores read: 2 MB, kept for a
 * developer's bench alone where no NetBattle is offered */
#if defined(__3DS__) || LEAN_LEVEL >= 2
#define LEAN_NO_INSTALL_RECORD 1
#else
#define LEAN_NO_INSTALL_RECORD 0
#endif

/* no network at all: the Square, its messages, a release's notes */
#ifdef __PSP__
#define LEAN_OFFLINE 1
#else
#define LEAN_OFFLINE 0
#endif

#endif
