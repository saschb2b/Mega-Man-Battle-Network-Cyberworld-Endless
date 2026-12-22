#ifndef CW_ROM_JP_H
#define CW_ROM_JP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* A Japanese cartridge laid out at the addresses of its USA build, in memory:
 * its own code, art, sound and text, the pieces moved and their calls and
 * pointers aimed again. Everything the engine knows by a USA address is then
 * where it looks. The numbers a run is made of (chip records, shop rows,
 * rewards, battles) are set as the USA build has them, so a seed gives one run
 * on every set. The tables hold places and operands, none of either ROM's
 * text, art or code (docs/rom/japan.md). */
typedef struct {
	const uint32_t (*part)[3];   /* the cartridge's place, the USA build's, the length: */
	size_t parts, mapped;        /* the first `mapped` by the cartridge's places, what a pointer is looked up in; then second copies */
	uint32_t code_end;           /* calls are read in the pieces from before here (the cartridge's place) */
	uint32_t ptr_end;            /* ... pointers in those that go before here (the USA build's) */
	const uint32_t *call_skip;   /* what looks like a call and is none, ascending */
	size_t call_skips;
	/* ascending places as steps of a byte, 255 for 255 and more to come: */
	const uint8_t *ptr_skip;     /* aligned words that only look like a pointer */
	const uint8_t *ptr_odd;      /* scripts' pointers, at any byte */
	const uint8_t *ram;          /* work RAM addresses that move with their area: down by ram_low below ram_edge, else by ram_high */
	size_t ptr_skips, ptr_odds, rams;
	uint32_t ram_edge, ram_low, ram_high;
	const uint32_t (*half)[2];   /* a place, its halfword: what no rule gives */
	size_t halves;
} RomJp;

extern const RomJp rom_jp_bn6, rom_jp_bn4rs, rom_jp_bn4bm;

/* `data`, a verified cartridge's 8 MB, laid out in place, once. False, the
 * bytes of no use, where memory runs short. */
bool rom_jp_prepare(uint8_t *data, const RomJp *jp);

#endif
