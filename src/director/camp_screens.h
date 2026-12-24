/* What the lab's great display shows in a base camp scene (camp_stage.h's
 * enum CampWall), a picture at a time: painted flat for its glass, or as
 * large as the game's; and what of the terminal's pages moves by itself. */
#ifndef CW_CAMP_SCREENS_H
#define CW_CAMP_SCREENS_H

#include "camp_stage.h"

/* What the display shows, painted flat, its glass's size, RGBA8888
 * (camp_paint.c), the count as it stands there, and its field, which all of
 * it is painted on. */
void camp_paint(uint32_t *to);
int camp_count_shown(void);
void camp_paint_field(int w, int h);
/* The small light on the wall's glass, `lit` to 256, a long way off and near
 * by, and where it is beside its name (WALL_NOW); and the grey spot, on that,
 * as large as the picture, or from so many times as near, in its middle */
enum { CAMP_ITS_X = 6, CAMP_ITS_Y = 37, CAMP_SPOT_X = 160, CAMP_SPOT_Y = 66, CAMP_SPOT_NEAR = 5 };
void camp_paint_small(int x, int y, int lit);
void camp_paint_near(int x, int y, int lit);
void camp_paint_spot(uint32_t *to, bool large);
void camp_paint_spot_near(uint32_t *to);
/* Central Area as the display has it, BN6's own map from high above
 * (camp_areas.c): made a step a frame, true once it is whole. Drawn into
 * RGBA8888 pixels, `w` a row, its corner at (x, y), in one of two sizes. Its
 * copy is `grown` along its paths, 0 none of it to CAMP_GROWN whole, and
 * comes and goes in brightness by `glow` (0-256). */
enum { CAMP_MAP_W = 144, CAMP_MAP_H = 92 };   /* the map's tiles, a unit each */
enum { CAMP_AREA_W = 115, CAMP_AREA_H = 74, CAMP_SMALL_W = 48, CAMP_SMALL_H = 31, CAMP_GROWN = 270 };
bool camp_areas_make(void);
void camp_areas_drop(void);
void camp_area_draw(uint32_t *px, int w, int x, int y, bool large);
void camp_area_copy(uint32_t *px, int w, int x, int y, bool large, int grown, int glow);

/* The display's scenes of Central Area (camp_screen.c): on its glass, `to`
 * as camp_paint's; and alone in the picture, the chat box left on it. Row
 * `y` of the `w` by `h` painted in `from`, torn or drawn together as the
 * display is at this frame. Whether a blip is heard now. */
void camp_screen_paint(uint32_t *to);
void camp_screen_picture(PictureInk *px, const PictureInk *v);
const uint32_t *camp_screen_row(const uint32_t *from, int w, int h, int y);
bool camp_screen_ping(void);
void camp_screen_drop(void);
/* The pages of MegaMan's log (camp_album.c), made a step a frame like
 * those, true once they are; and WALL_ALBUM painted, as camp_screen_paint's
 * or as large as the picture; whether one of its pages is laid down now. */
bool camp_album_make(void);
void camp_album_drop(void);
void camp_album_paint(uint32_t *to, bool large);
bool camp_album_lands(void);
/* One of those pages, RGBA8888, CAMP_PAGE_W by _H or on the wall's glass
 * CAMP_SLIP_W by _H; NULL while it is not made. The second is Central Area.
 * And all of them on the light at the lab's door (camp_door.c): WALL_DOOR
 * and WALL_LETS_GO painted, the pages it still holds, and whether it lets
 * go of one now. */
enum { CAMP_PAGES = 19, CAMP_PAGE_CENTRAL = 1, CAMP_PAGE_W = 44, CAMP_PAGE_H = 36, CAMP_SLIP_W = 18, CAMP_SLIP_H = 9 };
const uint32_t *camp_album_page(int page, bool large);
void camp_door_paint(uint32_t *to, bool large);
int camp_door_holds(void);
bool camp_door_lets_go(void);
/* Whether a letter comes on it at this frame: PAGE_TYPED's (camp_terminal.c),
 * WALL_STARTED's (camp_paint.c). The layer WALL_RISES reads, and whether it
 * is another than a frame ago. And whether the light on PAGE_TYPED nods or
 * hops at it, and whether it is off the page. */
bool camp_typed_key(void);
bool camp_typed_step(void);
bool camp_typed_gone(void);
bool camp_started_key(void);
int camp_deep_shown(void);
bool camp_deep_passes(void);

#endif
