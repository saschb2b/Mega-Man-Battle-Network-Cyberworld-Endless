/* Tab's spare arcade machine. Rows count up from the base. Only the
 * stack can be swapped, and only a landing can start a conversion. */
#ifndef CW_CONVERTER_H
#define CW_CONVERTER_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

enum {
	CONV_W = 6, CONV_H = 10, CONV_UNIT = 120, CONV_DROPS = 4,
	CONV_BLOCK = 9, CONV_SWAP = 5, CONV_CLEAR = 22, CONV_SHOT = 32,
	CONV_EMPTY = 102, CONV_BLINK = 15
};

typedef struct {
	int col, y, kind;
} ConverterDrop;

typedef struct {
	int x, y, repeat, swapped, sx, sy, destination[2];
	int height[CONV_W], stack[CONV_W][CONV_H];
	int glow[CONV_W], start[CONV_W], count[CONV_W], settle[CONV_W];
	int flash[CONV_W][CONV_H + 1];
	ConverterDrop fall[CONV_DROPS];
	int follow, charge, window, shot, enter, hp, maximum, over;
	unsigned score, best, smash, chain, pieces;
	uint32_t seed;
	bool running, done;
} Converter;

void converter_start(int round, unsigned beat);
void converter_keys(uint32_t held, uint32_t press);
int converter_result(void);
const Converter *converter_view(void);
void converter_draw(int x, int y, int tick);
void converter_describe(FILE *f);

#endif
