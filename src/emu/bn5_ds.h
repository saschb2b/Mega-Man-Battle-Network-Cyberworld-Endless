/* Double Team DS (USA), see tools/bn5_ds.py. File offsets in the
 * NDS header and the archive index. See docs/rom/bn5-ds.md. */
#ifndef CW_BN5_DS_H
#define CW_BN5_DS_H

#define BN5_DS_SIZE          0x02000000u
#define BN5_DS_SDAT           0xFBEC00u
#define BN5_DS_SOUND_BYTES    0x3AB090u    /* through the second SWAR */
#define BN5_DS_SONGS          0x140000u
#define BN5_DS_SEQ_END        0x1C9800u
#define BN5_DS_SAMPLES        0x760000u
#define BN5_DS_SAMPLES_END    0x7E0000u
#define BN5_DS_LAST_MUSIC     36
#define BN5_DS_CARD_PIX       0xB7F400u
#define BN5_DS_VIEW_PICTURE   0x731B64u
#define BN5_DS_CHIPS          0x429E8u
#define BN5_DS_CHIP_SIZE      40
#define BN5_DS_VIEW_CHIP_SIZE 44
#define BN5_DS_UPPER_NAMES    0x540000u
#define BN5_DS_CODE          0x0Cu
#define BN5_DS_ARM9          0x20u
#define BN5_DS_ARM9_SIZE     0x2Cu
#define BN5_DS_FNT           0x40u
#define BN5_DS_FAT           0x48u
#define BN5_DS_FAT_SIZE      0x4Cu
#define BN5_DS_ROOT          0xF000u
#define BN5_DS_RECORD_SIZE   8u

#endif
