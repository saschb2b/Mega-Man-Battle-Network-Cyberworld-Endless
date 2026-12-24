/* The small light's hand (docs/game/unknown.md, What it drew): a drawing is
 * a list of strokes, and it goes along them one after the other, through the
 * air between two of them. It has copied all its life and never drawn, so
 * no line of it is quite straight. On the lab's display (camp_drawing.c) and
 * from star to star (dream_stars.c). */
#ifndef CW_ITS_PEN_H
#define CW_ITS_PEN_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* The points of a line, one after the other, in the drawing's own pixels;
 * and among them what no point has for its first number */
typedef uint8_t PenPoint[2];
enum { PEN_LIFT = 250, PEN_DOTS, PEN_OVAL };
#define NEW             { PEN_LIFT, 0 }       /* the pen up, and down again at the next point */
#define ROUND_AT(x, y, r)  { PEN_OVAL, 0 }, { x, y }, { r, r }
#define EGG(x, y, a, b) { PEN_OVAL, 0 }, { x, y }, { a, b }
#define DOTTED          { PEN_DOTS, 1 }       /* from here on what is not there, */
#define DRAWN           { PEN_DOTS, 0 }       /* ... and what is */

/* A drawing as the pen's way: a pixel a step on the paper, PEN_AIR of them
 * through the air. */
enum { PEN_AIR = 4 };
typedef struct { uint8_t x, y, is; } PenStep;
enum { PEN_IN_AIR, PEN_ON_IT, PEN_PUT_DOWN };

/* The pen at (x, y), `n` steps of the `most` in `to` made so far */
typedef struct { PenStep *to; int n, most, bend, run; bool straight /* (another's) */, dotted, down, first; float x, y; } Pen;
/* ... along `n` of these */
void pen_along(Pen *p, const PenPoint *of, size_t n);

#endif
