#ifndef CW_ROM_DS_H
#define CW_ROM_DS_H

#include <stdbool.h>
#include <stdint.h>

/* One edition of the DS cartridge. The tables name places on the USA one
 * and in its prepared view. Another edition says where it keeps the same
 * things. Places and lengths only. docs/rom/bn5-ds.md */
typedef struct {
	const uint32_t (*piece)[3];   /* its place, the USA cartridge's, bytes */
	const uint32_t (*words)[3];   /* its own text: its place, the view's, bytes */
	const uint32_t (*table)[4];   /* that text's offsets: a table in the view, its entries, raised from this offset on by this much */
	const uint32_t (*half)[2];    /* a halfword of the view that no piece brings */
	unsigned pieces, texts, tables, halves;
	uint32_t sdat, sound_bytes;   /* its sound archive, staged through music bank 2's waves */
	unsigned banks, calls;        /* that archive's instrument banks and voice calls */
	const char *view;             /* the prepared view's SHA-1 */
} RomDs;
extern const RomDs rom_ds_us, rom_ds_jp;

/* Rebase the resources the BN5 installers read. No ROM image is written.
 * Only for a verified cartridge. docs/rom/bn5-ds.md */
typedef struct DsSource DsSource;
DsSource *rom_ds_source(const RomDs *ds);
/* What the cartridge holds at [off, off + size), put where the view keeps
 * it. False where nothing there is wanted, which NULL data only asks. */
bool rom_ds_feed(DsSource *src, uint8_t *view, const uint8_t *data, uint32_t off, uint32_t size);
bool rom_ds_prepare(uint8_t *view, const DsSource *src);

/* Unmapped storage in the verified view, a page of ROM_SPARE_PAGE bytes at
 * a time, each given once (rom_spare.h). */
uint8_t *rom_ds_spare_page(void);

#endif
