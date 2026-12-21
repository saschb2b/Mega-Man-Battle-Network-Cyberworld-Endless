/* One customer's order at the NetCafe counter. */
#ifndef CW_BARISTA_H
#define CW_BARISTA_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

enum { BREW_BASE, BREW_MILK, BREW_SUGAR, BREW_TOP, BREW_STEPS, BREW_OPTIONS = 3 };
enum { BREW_POUR = 20, BREW_LIFT = 20, BREW_SIP = 36, BREW_REACT = 48, BREW_SERVE = 72 };

typedef struct {
	int face, step, choice, pour, serve, fix, reach;
	int guest;
	bool refill;
	int cup[BREW_STEPS], want[BREW_STEPS];
	const char *name;
} Barista;

Barista barista_ticket(int round, unsigned beat);
void barista_start(int round, unsigned beat);
void barista_keys(uint32_t press);
void barista_draw(int x, int y, int tick);
void barista_describe(FILE *f);
int barista_result(void);
const Barista *barista_view(void);

#endif
