/* Another Battle Network game's songs in BN6 (docs/multirom/): a song's
 * MP2K data copied from that game's ROM into BN6's in-memory free space,
 * its pointers moved, and entered in one of BN6's empty song slots, where
 * BN6's own sound engine plays it as one of its own. */
#ifndef CW_XSONG_H
#define CW_XSONG_H

#include <stdbool.h>
#include <stdint.h>

/* A song's sequence (`n` bytes from its first track to its header's end,
 * `base` its address in its own ROM) walked from each track's start
 * (`starts`, offsets in it) as the sequencer would: the offsets of the
 * pointers GOTO, PATT and REPT carry (`ptrs`, `maxptrs` at most), and the
 * voices VOICE selects, a bit per program in `programs`. False where a
 * pointer leaves the sequence or the lists are full. */
bool xsong_walk(const uint8_t *seq, uint32_t n, uint32_t base, const uint32_t *starts, int nstarts, uint32_t *ptrs, int *nptrs, int maxptrs,
                uint8_t programs[16]);

/* A track of such a sequence (`start` its offset) run as the sequencer
 * runs it, each command's arguments and running status read: the voices
 * its VOICEs select and the keys its notes and EOTs give, a bit each in
 * `programs` and `keys` (a drum kit's sub-voice is its note's key). False
 * where a pointer leaves the sequence or its branches are too many. */
bool xsong_track_keys(const uint8_t *seq, uint32_t n, uint32_t base, uint32_t start, uint8_t programs[16], uint8_t keys[16]);

/* Song `song` of extra ROM `xrom` (XRomId) in BN6: the BN6 song id that
 * plays it, or `fallback` where it cannot be. The first call copies in
 * every song the other games' areas play (docs/multirom/), in their
 * order, so each has the same place in every session; again where the
 * core's ROM copy was made anew. */
int xsong_install(int xrom, int song, int fallback);
/* A sound of extra ROM `xrom` (a song its battles start, issue #82's tracks)
 * in BN6, played by the players its game names for it (BN6's 32 are
 * BN5's): the BN6 song id that plays it, its slot of its own (its game's
 * sounds that are no BN6 song, each at a fixed slot whichever track plays it),
 * copied there by the first install that needs it, after the areas' songs
 * and their games' themes; `fallback` where it has no slot or cannot be. */
int xsong_install_sound(int xrom, int song, int fallback);
/* The slot a sound of extra ROM `xrom` that is no BN6 song takes (BN6's
 * song of its number another), -1 for any other: what the differential
 * tells BN6's own song of that number from the copy by. */
int xsong_sound_slot(int xrom, int song);
/* The song a BN6 slot plays a copy of: its number in its own game (the
 * game in *xrom where not NULL), -1 for a slot of BN6's own. For a reader
 * comparing the two games' sounds (the differential). */
int xsong_copy_of(int slot, int *xrom);
/* ... and the song of extra ROM `xrom` the copy with this header is, -1
 * where it is none of its (src/audio/music_ds.c) */
int xsong_with_header(int xrom, uint32_t header);
/* The slot of BN6's live song table (grown or not, src/emu/song_table.h) whose entry's header is `header`, -1 none
 * (the differential's trace: a song a player began, by its number) */
int xsong_slot_holding(uint32_t header);

/* Song `song` of extra ROM `xrom` laid out in `out` (`room` bytes, zeroed
 * first) as it would stand from bus address `at` (word-aligned): its
 * sequence, its voice group and what the voices it selects point at, every
 * pointer in them moved there (a moved family's sound, xvirus.c's XvSong).
 * Its header's address, 0 where it cannot be read or does not fit. Nothing
 * is written into the core, and the songs xsong_install copies are left as
 * they are. */
uint32_t xsong_pack(int xrom, int song, uint32_t at, uint8_t *out, uint32_t room);
/* As much of a ROM as a song is read from: `size` of its bytes from bus
 * address `at`, its song table's address, whose it is (XRomId, or a number
 * past those). Extra ROM `xrom` whole: empty where it is not read */
typedef struct {
	const uint8_t *data;
	uint32_t at, size, table;
	int id;
} XsongPart;
XsongPart xsong_part(int xrom);
/* Room songs are laid out in, as it would stand from bus address `at`, and
 * how much of it they took */
typedef struct {
	uint8_t *out;
	uint32_t at, size, used;
} XsongRoom;
/* `n` of its songs laid out as xsong_pack lays one, what they share once,
 * in `rooms` in turn: their headers' addresses into `headers`. False where
 * one cannot be read or the rooms are full */
bool xsong_pack_all(const XsongPart *from, const uint16_t *songs, int n, XsongRoom *rooms, int nrooms, uint32_t *headers);
/* BN5's songs in BN6 played from other rows of BN5's table, the one `row`
 * names for each (0: its own), from now on (src/audio/bn5_gba.h); NULL all
 * their own again. Their slots stay, and so does where everything else
 * lies: the rows' songs are laid over the room of BN5's, which are kept and
 * put back. Whoever calls it begins a song the game plays anew. */
void xsong_bn5_rows(int (*row)(int song));
/* A sound of extra ROM `xrom` another installer copied into its fixed slot
 * itself (a moved family's, packed with xsong_pack into its own room) noted
 * there, as xsong_install_sound would have: the other tracks' installs find
 * it, and xsong_copy_of names it. False where `slot` is not the sound's. */
bool xsong_found(int xrom, int song, int slot);
/* A sound of extra ROM `xrom` in BN6 at the one slot fixed for it (issue
 * #82's shared allocations: one sound one slot, whichever track copies
 * it; BN5's chips' code, xchips_code.c), played by the players its game
 * names: `slot`, copied now where the slot still holds BN6's empty header
 * or before (another track's copy noted there); -1 where it cannot be (the
 * slot another song's, not the one xsong_sound_slot gives the sound, or the
 * sound copied at another slot). */
int xsong_install_at(int xrom, int song, int slot);

#endif
