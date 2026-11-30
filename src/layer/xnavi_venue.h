/* BN4's tournament venue in BN6 (xnavi_venue.c; docs/game/tournament.md,
 * docs/rom/bn4.md): the hologram projector of its stages, and a Navi's
 * hologram over it. Both are copied into a place of their own
 * (FREE_VENUE) and listed at list-7 numbers Gregar leaves on its
 * placeholder, so a layer's NPC list names the same numbers whatever
 * tournament stands on it: which projector and whose hologram is set as
 * the layer begins, and again once a CONTINUE's state is back. */
#ifndef CW_XNAVI_VENUE_H
#define CW_XNAVI_VENUE_H

/* Two of Gregar's list-7 numbers that point at its placeholder sprite in
 * the player's ROM, free as BN6_FLAME_SLOT is (docs/rom/bn4.md, The
 * tournament venues' hologram projector): the projector's, and the
 * hologram's over it */
#define BN6_PROJECTOR_SLOT 0x7D
#define BN6_HOLOGRAM_SLOT  0x0D

/* The projector of the venue of rank `rank` (0 The Den Battle Tournament's
 * DenDome, 1 The Eagle Tournament's, 2 and up The Red Sun Tournament's):
 * BN4's list-7 sprite, copied whole. The list-7 number that shows it, -1
 * where it cannot be (BN4's ROM not read). */
int xnavi_projector(int rank);
/* A hologram of a Navi: sprite `index` of list `list` of ROM `xrom` (-1:
 * BN6's own), every palette of it turned cyan, as BN4's holograms are
 * their sprites in a cyan palette of their own. The list-7 number that
 * shows it, -1 where it cannot be. One at a time. */
int xnavi_hologram(int xrom, int list, int index);

#endif
