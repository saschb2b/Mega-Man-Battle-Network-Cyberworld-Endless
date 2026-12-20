#ifndef CW_ROM_DS_H
#define CW_ROM_DS_H

#include <stdbool.h>
#include <stdint.h>

/* Rebase the resources the BN5 installers read. No ROM image is written.
 * Only for the verified US Double Team DS cartridge. docs/rom/bn5-ds.md */
typedef struct DsSource DsSource;
DsSource *rom_ds_source(void);
void rom_ds_feed(DsSource *src, uint8_t *view, const uint8_t *data, uint32_t off, uint32_t size);
bool rom_ds_prepare(uint8_t *view, const DsSource *src);

#ifdef __PSP__
/* Unmapped storage in the verified view, reserved once for gpSP. */
#define DS_PAGE_SIZE 32768u
uint8_t *rom_ds_spare_page(void);
#endif

#endif
