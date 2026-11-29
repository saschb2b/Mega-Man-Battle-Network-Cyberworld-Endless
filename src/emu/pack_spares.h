/* What MegaMan's Pack holds of a chip in a code, what his three folders
 * hold of it (Folder1, Folder2 and the ExtraFolder) and the spares past
 * them, read from the game's RAM (pack_spares.c): the copies a Trade
 * Central trade and the chip archive may take (docs/online/trade-central.md;
 * docs/game/meta/archive.md), never a folder's. */
#ifndef CW_PACK_SPARES_H
#define CW_PACK_SPARES_H

#define PACK_FOLDERS 3   /* Folder1, Folder2 and the ExtraFolder: 30 entries each, 0x3C apart */

/* The Pack's copies of chip `id` in code `code` (0-25, 26 '*'); -1 where
 * the chip has no such code or the Pack cannot be read */
int pack_held(unsigned id, unsigned code);
/* ... in the three folders (99 where they cannot be read) */
int pack_in_folders(unsigned id, unsigned code);
/* ... the copies past the folders', 0 none */
int pack_spare(unsigned id, unsigned code);

#endif
