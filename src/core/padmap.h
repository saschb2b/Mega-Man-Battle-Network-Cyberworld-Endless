/* Which of a controller's buttons, triggers and stick directions is which
 * GBA button (issue #37): the map per layout family, pad.ini's text, the
 * face-button presets, the labels a pad has printed on its buttons, and
 * Android's Joy-Con mappings. Arithmetic alone, tested without SDL
 * (tests/test_core.c): a pad's inputs are numbered as SDL numbers its
 * buttons (SDL_CONTROLLER_BUTTON_*, held to that in pads.c), its axes'
 * directions after them, and named as SDL names them in its mapping
 * strings ("a", "leftshoulder", "lefttrigger", "-lefty"). */
#ifndef CW_PADMAP_H
#define CW_PADMAP_H

#include <stdbool.h>
#include <stdint.h>

enum {
	PAD_BUTTONS = 21,               /* SDL_CONTROLLER_BUTTON_MAX, since SDL 2.0.14 */
	PAD_AXES = 6,                   /* SDL_CONTROLLER_AXIS_MAX */
	PAD_AXIS_FIRST = PAD_BUTTONS,   /* an axis pushed one way: PAD_AXIS_FIRST + axis * 2, + 1 the positive way */
	PAD_INPUTS = PAD_AXIS_FIRST + PAD_AXES * 2,
	PAD_NONE = 255,
};
#define PAD_AXIS(axis, positive) (PAD_AXIS_FIRST + (axis) * 2 + ((positive) ? 1 : 0))
/* (SDL's buttons this file names) */
enum { PAD_A, PAD_B, PAD_X, PAD_Y, PAD_BACK, PAD_GUIDE, PAD_START, PAD_LEFTSTICK, PAD_RIGHTSTICK,
       PAD_LEFTSHOULDER, PAD_RIGHTSHOULDER, PAD_DPUP, PAD_DPDOWN, PAD_DPLEFT, PAD_DPRIGHT, PAD_MISC1,
       PAD_TOUCHPAD = PAD_MISC1 + 5 };
#define PAD_LEFTTRIGGER PAD_AXIS(4, true)
#define PAD_RIGHTTRIGGER PAD_AXIS(5, true)

/* A joystick SDL makes no controller of (issue #112: an 8BitDo Micro, a
 * browser's pad it does not know), read as it is: its buttons, its first
 * hat's four ways and its axes each way, numbered in that order and named
 * in pad.ini as SDL's mappings name a joystick's inputs ("b0", "h0.1" up,
 * "h0.2" right, "h0.4" down, "h0.8" left, "-a1"). */
enum {
	PAD_RAW_BUTTONS = 32,
	PAD_RAW_HAT = PAD_RAW_BUTTONS,                 /* + 0 up, 1 right, 2 down, 3 left */
	PAD_RAW_AXIS_FIRST = PAD_RAW_HAT + 4,
	PAD_RAW_AXES = 8,
	PAD_RAW_INPUTS = PAD_RAW_AXIS_FIRST + PAD_RAW_AXES * 2,
	PAD_INPUTS_MOST = PAD_RAW_INPUTS,              /* (a family's most: one bit each in a 64-bit set) */
};
#define PAD_RAW_AXIS(axis, positive) (PAD_RAW_AXIS_FIRST + (axis) * 2 + ((positive) ? 1 : 0))

/* What SDL's names mean on a pad: where an Xbox pad has the button (a at
 * the bottom, b on the right: Xbox, PlayStation and other pads, a browser's
 * every pad), or, on Nintendo's (with SDL 2's default labels), the button
 * marked so (a on the right). A map each, so a choice made on one kind of
 * pad keeps its place on the other; and one for the joysticks read raw. */
enum { PAD_FAMILY_XBOX, PAD_FAMILY_NINTENDO, PAD_FAMILY_RAW, PAD_FAMILIES };
/* What is printed on the buttons, for the screen's words. The last three
 * have a PlayStation's marks and call some of the others by another name:
 * the PlayStation 4 has Share and Options, the one before it Select and
 * Start, the one after it Create, and a PSP's and a Vita's own shoulders
 * are L and R. */
enum { PAD_STYLE_GENERIC, PAD_STYLE_XBOX, PAD_STYLE_PLAYSTATION, PAD_STYLE_NINTENDO, PAD_STYLE_PS3, PAD_STYLE_PS5, PAD_STYLE_PSP, PAD_STYLES };
/* The style whose marks those are: PlayStation's for each of its own; and
 * what a pad of it is called in the log ("a PlayStation 3 pad") */
int padmap_marks(int style);
const char *padmap_style_name(int style);

#define PAD_GBA 10   /* the GBA's buttons, a bit each in buttons.h's order */
#define PAD_FAST 10  /* ... then the engine's own: fast forward's (BTN_FAST) */
#define PAD_CAPSULE 11 /* ... and the capsule's (BTN_CAPSULE) */
#define PAD_ROWS 12  /* the buttons a pad sets: the GBA's and the engine's own */
#define PAD_PER 4    /* the most inputs one button has */

/* Per family and button its inputs, PAD_NONE after the last. */
typedef struct { uint8_t in[PAD_FAMILIES][PAD_ROWS][PAD_PER]; } PadMap;

/* The defaults, the same names on both families: the D-pad and the left
 * stick move, a is A and b is B, the shoulders L and R and the left
 * trigger L too, start is START and back SELECT, the right trigger and
 * the right stick's press fast forward, and the top one of the four face
 * buttons opens the capsule (y, or x on Nintendo's). A raw joystick's: the
 * hat and the first two axes move, b0 is A and b1 B, b3 the capsule, b4 or
 * b6 L, b5 or b7 R, b9 or b11 START, b8 or b10 SELECT (a pad's common
 * order, and 8BitDo's), and fast forward on none. Every GBA button keeps
 * an input; the engine's own may have none. */
void padmap_default(PadMap *m);
void padmap_default_family(PadMap *m, int family);
bool padmap_same(const PadMap *a, const PadMap *b);
/* The buttons (BTN_*, the engine's own too) an input presses on a family's pads. */
uint32_t padmap_bits(const PadMap *m, int family, int input);
/* `input` made button `gba`'s only one; a button that had it gives it
 * up, and one left with none takes the inputs `gba` had (two swap), so
 * every GBA button keeps one (where none would, nothing changes). */
void padmap_bind(PadMap *m, int family, int gba, int input);
/* The controls screen's slots (MAIN 0, ALSO 1): how many inputs a
 * button has; `input` put in a slot (past its last, after it), taken from
 * any other button: the button it was taken from (one left with none
 * takes the input replaced, the two swap), PAD_SLOT_ALONE for none,
 * PAD_SLOT_REFUSED where it was a GBA button's only input and none was
 * replaced; a slot cleared, false where it is a GBA button's last. */
enum { PAD_SLOT_ALONE = -1, PAD_SLOT_REFUSED = -2 };
int padmap_count(const PadMap *m, int family, int gba);
int padmap_set_slot(PadMap *m, int family, int gba, int slot, int input);
bool padmap_clear_slot(PadMap *m, int family, int gba, int slot);
/* SDL's name for an input ("a", "-lefty", "lefttrigger") and back
 * (PAD_NONE for none such); a family's own (a raw joystick's "b3"). */
const char *padmap_name(int input);
int padmap_input(const char *name);
const char *padmap_name_of(int family, int input);
int padmap_input_of(int family, const char *name);
int padmap_inputs(int family);
/* A browser's hat given as one axis (Chrome's, issue #112): -1 up, then
 * an eighth of the way round each 2/7 (up-right, right, down-right, down,
 * down-left, left, up-left), over 1 at rest; SDL's hat bits (1 up, 2
 * right, 4 down, 8 left). */
int padmap_pov_hat(double v);
/* A button's name in the files ("UP" ... "SELECT", "FAST", "CAPSULE") and back (-1). */
const char *padmap_gba_name(int gba);
int padmap_gba(const char *name);
/* The words on the button, in a pad's style: "A", "Cross", "LB", "ZL";
 * a family's own (a raw joystick's "Btn 4", "Hat up", "Axis 2+"). */
const char *padmap_label(int style, int input);
const char *padmap_label_of(int family, int style, int input);

/* The face-button presets: as labeled; on an Xbox-like pad B on X, left
 * of A as the GBA has it (issue #37, CybeastID); A and B swapped. */
int padmap_presets(int family);
const char *padmap_preset_name(int family, int style, int preset);
/* What it puts on A and B, in the style's words ("A, B on X") */
const char *padmap_preset_about(int family, int style, int preset);
void padmap_preset_apply(PadMap *m, int family, int preset);
/* The preset A and B are on now, or -1 (set by hand) */
int padmap_preset_of(const PadMap *m, int family);

/* pad.ini: [pad], [nintendo] and [joystick], a line per button, "A = a, x".
 * Parsed over the defaults (a family or button the file leaves out keeps
 * them, but for inputs of the engine's own that a button before them has:
 * a file from before fast forward keeps R on the right trigger); returns
 * the lines not understood, said in `errors`. */
int padmap_parse(const char *text, PadMap *m, char *errors, int size);
int padmap_format(const PadMap *m, char *out, int size);

/* Android's Joy-Cons (SDL 2.32 makes no mapping for a left one, which has
 * no A, B, X or Y): the mapping after the GUID, a name and SDL's fields;
 * each its half of a pad where both are there, else a small pad held
 * sideways. NULL for another product. */
const char *padmap_joycon(int product, bool pair);

#endif
