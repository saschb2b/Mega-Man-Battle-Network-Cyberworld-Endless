#ifndef CW_REPLAY_GALLERY_H
#define CW_REPLAY_GALLERY_H

#include "battle_tape.h"
#include <stdio.h>

enum { REPLAY_WINDOW_H = 140 };

#if CW_BATTLE_CLIPS
bool gallery_open(void);
bool gallery_grid(void);
void gallery_toggle(void);
bool gallery_back(void);
void gallery_update(void);
void gallery_tap(int x, int y);
void gallery_draw(int x, int y);
void gallery_describe(FILE *f);
#ifdef __APPLE__
bool replay_share_apple(const char *path, bool present);
#endif
#else
static inline bool gallery_open(void) { return false; }
static inline bool gallery_grid(void) { return false; }
static inline void gallery_toggle(void) {}
static inline bool gallery_back(void) { return false; }
static inline void gallery_update(void) {}
static inline void gallery_tap(int x, int y) {}
static inline void gallery_draw(int x, int y) {}
static inline void gallery_describe(FILE *f) {}
#endif
#endif
