/* Navis moved into BN6's own battle engine (issue #82; docs/multirom/navis.md,
 * Transplanted Navis; docs/engine/emulation/memory.md, the free space): a Navi's own
 * code copied from its game's ROM by the families' code mover
 * (xvirus_move.h), its state table laid out BN6's way, its entries in
 * BN6's Navi tables grown for them (xnavi_room.h), its ids, names, reward
 * rows and battle sprite (xnavi_sprites.h). Each install all or nothing:
 * every write staged and made only once every check has passed. */
#ifndef CW_XNAVI_INSTALL_H
#define CW_XNAVI_INSTALL_H

#include <stdbool.h>
#include <stdint.h>

#include "xnavi_dark.h"
#include "xnavi_recipe.h"
#include "xvirus.h"

/* What xnavi_install_all puts in */
enum {
	XNAVI_BN5,       /* BN5's Navis whose code is proven against BN5's own (xnavi_bn5.h), where its ROM is read */
	XNAVI_CONTROL,   /* --dev xnavicontrol: the control instead, BN6's own HeatMan (AI 1) moved through the same steps as AI XN_FIRST_AI
	                    with ids XN_FIRST_ID on, which must play frame for frame as HeatMan does (tools/xcontrol.py --navi) */
	XNAVI_NONE,      /* --dev nonavis: none */
};
/* The Navis a battle may meet, installed once a core as it starts (after
 * the moved objects, before BN5's chips' code and the families: xinstall.h):
 * their ids then spawn them (the foes step), and data.c reads those ids as
 * the engine does (EnemyMoved). */
void xnavi_install_all(int which);
/* ... and the Navis installed after BN5's chips' code (XNavi.after_chips: DarkProto, whose shield and blade are the chips'
 * copies), once a core, where xnavi_install_all put BN5's in */
void xnavi_install_after_chips(void);
/* One Navi into the core's ROM copy (the rooms grown first): true once it
 * is there (now or before); false, nothing of it written, where any check
 * failed (the log says which). */
bool xnavi_install(const XNavi *n);
/* Palette offset at spawn for the version's record, for the same
 * battle sprite in an arena. */
int xnavi_palette(const XNavi *n, int version);
/* A MegaMan of another game's of the player's kind (xnavi_player.h): his code moved, `tables` called to write his kind's
 * entries, his ids given `kind` and his AI, named and their reward rows set as a Navi's; registered as the Navis are
 * (xnavi_bn6_id) */
bool xnavi_install_player(const XNavi *n, uint8_t kind, void (*tables)(const XNavi *n));
/* Enemy id `id` of BN5's (a Navi's version) as the engine has it once its
 * Navi is installed; -1 where it is not. */
int xnavi_bn6_id(int id);
/* ... and BN4 Red Sun's enemy id `id` (a Navi's version: his V1 the first of four, BN4_NAVI_FIRST_ID on) once his Navi is
 * installed (where BN4's ROM is read, after its families: xinstall.c); -1 where it is not */
int xnavi_bn4_id(int id);

#endif
