/* The Battle Lab's builder's words (lab_text.c): the PET's text of a
 * screen of ours, in KeyItem's voice (docs/voice/rules.md). */
#ifndef CW_LAB_TEXT_H
#define CW_LAB_TEXT_H

#include <stdbool.h>
#include <stddef.h>

#include "lab_battle.h"

extern const char lab_title[], lab_go[];
extern const char *const lab_tabs[4];
extern const char lab_row_preset[], lab_row_area[], lab_row_song[], lab_row_folder[], lab_row_realop[], lab_own_song[], lab_plain_field[];
/* B at a page's own place: the question, and its two answers */
extern const char lab_ask_leave[], lab_yes[], lab_no[];
/* a STAGE row's value in the information box: its name as a line, ended as the box's other lines end */
void lab_info_value(char *out, size_t n, const char *name);
/* STAGE's folder row: whose folder the battle is fought with, and how the Lab's is changed */
void lab_info_folder(char *out, size_t n, bool labs);
/* STAGE's Real-Op row: whether MegaMan fights autonomously */
void lab_info_realop(char *out, size_t n, bool on);
/* A panel type's name (BN6_PANEL_TYPE), "" for none of BN6's */
const char *lab_panel_name(int type);
/* "V2", "SP", "Rare" as a row names a version (0-5) */
const char *lab_version_word(int version);
/* A Navi's version as a row names it: BN6's guardians' (kind 0: V1, EX,
 * SP), another game's (1: V1, V2, V3, SP), a super boss's form (2) */
const char *lab_navi_word(int kind, int version);
/* The information box of a Navi's row, and of a foe that cannot join a Navi */
void lab_info_navi(char *out, size_t n, int hp, int wins);
void lab_info_alone(char *out, size_t n);
/* A count of the foes set, "2/4" */
void lab_count_words(char *out, size_t n, int foes, int most);
/* BN6's field `field` as the preset's value */
void lab_preset_words(char *out, size_t n, int field);
/* The information box: a family's row (complete: its HP and deletions;
 * not yet: its gauge), a family lifted, a panel, the button with nothing
 * set, and how the last battle ended */
void lab_info_family(char *out, size_t n, int hp, int deleted);
void lab_info_gauge(char *out, size_t n, int deleted, int complete);
void lab_info_lifted(char *out, size_t n, const char *name, int foes, int most);
void lab_info_panel(char *out, size_t n, const char *panel, const char *foe);
void lab_info_empty(char *out, size_t n);
void lab_info_result(char *out, size_t n, const LabResult *r);
/* A kept set's row ("Set 2"), its value (its foes, or that it holds none)
 * and what the information box says of it: its best win, or none yet */
void lab_set_words(char *out, size_t n, int slot);
void lab_set_value(char *out, size_t n, int foes);
/* A background's or a song's name on STAGE: `name`, after its game's `tag` where it is another game's ("BN5 ACDC
 * Area"), and numbered where it is the `second` of an area's two ("Central 2") */
void lab_stage_words(char *out, size_t n, const char *tag, const char *name, bool second);
void lab_info_set(char *out, size_t n, int foes, int bust, int frames, int hp_lost);

#endif
