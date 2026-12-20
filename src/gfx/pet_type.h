/* The PET's normal line and its compact labels on the finer UI grid. */
#ifndef CW_PET_TYPE_H
#define CW_PET_TYPE_H

#include <SDL.h>
#include <stdbool.h>

void pet_type_row(int ch, int y, int x, int length);
bool pet_type_text(int x, int y, const char *s, SDL_Color ink, SDL_Color shade, const uint8_t *widths, int cell, int spare);
bool pet_type_caps(int x, int y, const char *s, SDL_Color ink, SDL_Color shade);
bool pet_type_mini(int x, int y, const char *s, SDL_Color ink);
bool pet_type_pixel(int x, int y, const char *s, SDL_Color ink, SDL_Color shade, const uint8_t *widths);

#endif
