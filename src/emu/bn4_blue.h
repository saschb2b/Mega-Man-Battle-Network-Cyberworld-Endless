/* Blue Moon (USA) relative to the BN4 recipes' Red Sun addresses.
 * ROM offsets throughout. See docs/rom/bn4.md, Blue Moon. */
#ifndef CW_BN4_BLUE_H
#define CW_BN4_BLUE_H

#define BN4_BLUE_MAPS       4u
#define BN4_BLUE_SCREEN     8u
#define BN4_BLUE_ACTORS    12u
#define BN4_BLUE_SOUND     20u
#define BN4_BLUE_LINES    120u
#define BN4_BLUE_TILES   1212u
#define BN4_BLUE_ART     1292u
#define BN4_BLUE_DESCS   1392u

/* Half-open spans used by the shared battle and bracket recipes. */
#define BN4_MENU_LOOKUP      0x002908u
#define BN4_MENU_LOOKUP_END  0x002934u
#define BN4_BATTLE_HELPERS   0x00AD2Au
#define BN4_HELPERS_END      0x00B134u
#define BN4_ATTACK_CALLS     0x00C0A6u
#define BN4_ATTACK_CALLS_END 0x00C0DAu
#define BN4_EFFECT_CALLS     0x00C720u
#define BN4_EFFECT_CALLS_END 0x00C75Cu
#define BN4_FIELD_CALLS      0x00E108u  /* starting at BN4_WIND_SPAWN_CALL */
#define BN4_FIELD_CALLS_END  0x00E174u
#define BN4_HIT_CALLS        0x01002Au
#define BN4_HIT_CALLS_END    0x01013Au
#define BN4_STATUS_CALLS     0x013234u  /* starting at BN4_MOLOKO_CLEAR_PARALYSIS */
#define BN4_STATUS_CALLS_END 0x013464u
#define BN4_ICON_CALLS       0x01949Eu
#define BN4_ICON_CALLS_END   0x0197D8u
#define BN4_BRACKET_DATA     0x043814u
#define BN4_BRACKET_END      0x043F34u
#define BN4_SPAWN_LISTS      0x044844u
#define BN4_SPAWN_LISTS_END  0x044888u
#define BN4_FREE_PLATES      0x0455C0u
#define BN4_FREE_PLATES_END  0x0455E0u
#define BN4_MENU_TYPES_END   0x054180u
#define BN4_ACTORS           0x0B34D8u
#define BN4_ACTORS_END       0x0F5124u
#define BN4_PLATE_DATA       0x103F90u
#define BN4_PLATE_END        0x104710u
#define BN4_PLATE_LINES      0x4B7E50u
#define BN4_FACE_PALS_END    0x70C340u
#define BN4_NAMES_END        0x74B180u
#define BN4_DESCS_END        0x750200u

/* The targets of cross-region calls and literals in those spans. */
#define BN4_MAP_CALLS        0x022D8Au
#define BN4_MAP_CALLS_LAST   0x02DF2Cu
#define BN4_MENU_CALLS       0x0406A4u
#define BN4_MENU_CALLS_LAST  0x04E558u
#define BN4_ACTOR_CALLS      0x053908u
#define BN4_ACTOR_PTR_LAST   0x109B1Du
#define BN4_LATE_PTR_FIRST   0x109EF1u
#define BN4_LATE_PTR_LAST    0x10EA95u
#define BN4_DIV_LAST         0x111894u
#define BN4_MENU_FIRST       0x4B5B70u
#define BN4_CHIP_ICON_FIRST  0x7400F8u

#endif
