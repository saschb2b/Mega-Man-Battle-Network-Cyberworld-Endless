/* Double Team DS (USA), for tools/bn5_ds.py only. File offsets in the
 * NDS header and the archive index. See docs/rom/bn5-ds.md. */
#ifndef CW_BN5_DS_H
#define CW_BN5_DS_H

#define BN5_DS_SIZE          0x02000000u
#define BN5_DS_CODE          0x0Cu
#define BN5_DS_ARM9          0x20u
#define BN5_DS_ARM9_SIZE     0x2Cu
#define BN5_DS_FNT           0x40u
#define BN5_DS_FAT           0x48u
#define BN5_DS_FAT_SIZE      0x4Cu
#define BN5_DS_ROOT          0xF000u
#define BN5_DS_RECORD_SIZE   8u

#endif
