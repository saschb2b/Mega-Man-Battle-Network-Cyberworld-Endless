/* The chip archive (issue #918, docs/game/meta/archive.md): Dad's lab keeps
 * chip data a run sends it from its spares, one chip of each code. A kind
 * whose every code has been sent is archived, in the profile for good, and
 * enough archived kinds make the first gift of a dive a pack of them
 * (layer_objs.c's gift). What it keeps is the profile's (save.h's
 * `archive`); what is sent, and from what, the archive Mr.Prog's in Lan's
 * HP (archive_prog.c). */
#ifndef CW_ARCHIVE_H
#define CW_ARCHIVE_H

#include <stdbool.h>
#include <stdint.h>

/* the archived kinds each step of the pack needs: one chip at the first,
 * two at the second, three at the third */
#define ARCHIVE_STEP_1 10
#define ARCHIVE_STEP_2 25
#define ARCHIVE_STEP_3 50
#define ARCHIVE_PACK_MOST 3

/* What a send did: nothing (no such code, sent already, no chip a run
 * holds), a code sent, the kind's last code sent */
enum { ARCHIVE_NONE, ARCHIVE_SENT, ARCHIVE_KIND };

/* The chips the gift's pack holds at `kinds` archived, 0 to
 * ARCHIVE_PACK_MOST; the kinds the next step needs, 0 past the last.
 * Numbers only: the tests hold them. */
int archive_pack_of(int kinds);
int archive_next_step(int kinds);
/* The mask of a chip of `ncodes` codes whole */
int archive_whole_of(int ncodes);

/* Whether chip `id` is a kind the archive takes: one a run can hold
 * (chip_pool_tier), with a code */
bool archive_takes(int id);
/* The codes of chip `id` sent, a bit each by its ChipInfo code's place */
int archive_mask(int id);
/* Code `code` (0-25, 26 '*') of chip `id`: its place among its codes, -1
 * none */
int archive_slot(int id, int code);
/* Whether the archive lacks code `code` of chip `id`, a kind it takes */
bool archive_lacks(int id, int code);
/* How many of chip `id`'s codes are still to send (0: archived), and how
 * many it has */
int archive_left(int id);
int archive_codes(int id);
bool archive_done(int id);
/* Code `code` of chip `id` sent: ARCHIVE_*. The profile is the caller's
 * to save. */
int archive_send(int id, int code);
/* The archived kinds, every chip id once */
int archive_kinds(void);
/* The chips the gift's pack holds for this profile */
int archive_pack(void);
/* The first `kinds` standard kinds a run can hold archived whole (by id),
 * for pictures and tests (--dev archive=N, devtools.h); not saved by this */
void archive_fill(int kinds);
/* Up to `most` archived standard chips, each kind once, drawn by `seed`
 * (the run's layer seed: the same layer gives the same pack), into
 * `ids`: how many */
int archive_pack_pick(uint32_t seed, int *ids, int most);

#endif
