/* BN6's speakers by their mugshot, the number a script's F5 takes
 * (docs/rom/graphics.md, Mugshots). Townsfolk of sprite list 5 have the face
 * of their sprite less 0x20, Navis of list 6 that of their sprite. */
#ifndef CW_BN6_FACES_H
#define CW_BN6_FACES_H

#define FACE_NONE    -1
#define FACE_LAN     0x00
#define FACE_MAYL    0x01
#define FACE_DEX     0x02
#define FACE_YAI     0x03
#define FACE_MICK    0x14
#define FACE_ROLL    0x38
#define FACE_GUTS    0x39
#define FACE_GLIDE   0x3A
#define FACE_MICK_NAVI 0x57
#define FACE_CHAUD   0x04
#define FACE_DAD     0x05
#define FACE_MOM     0x06
#define FACE_ELDER   0x19   /* an old man with a cane */
#define FACE_WILY    0x1D
#define FACE_MEGAMAN 0x37
#define FACE_CLERK   0x33   /* AsterLand's clerk, the Order Service's (docs/rom/world.md, Home's shops) */
#define FACE_PROG    0x3C   /* Mr. Prog */
#define FACE_NAVI    0x3E   /* a Normal Navi, the Net Dealers' own */
#define FACE_NAVI_ROSE  0x3F /* ... the same face in rose, in brown */
#define FACE_NAVI_BROWN 0x40
#define FACE_TECH    0x45   /* GirlNavi, the NaviCust vendor (shop 3's keeper, 0x42, is the Net Dealer's GreenNavi on the map) */
#define FACE_HEEL    0x43   /* a HeelNavi */
#define FACE_HEEL_RED 0x44  /* ... in red */
#define FACE_TECH_GOLD 0x46 /* GirlNavi in gold */
#define FACE_LAB     0x41   /* BN6's teal Navi, the Battle Lab's keeper (docs/game/battle-lab.md) */
#define FACE_CAMP_MAN   0x10   /* the base camp's two (docs/game/base-camp.md): a man in a white coat, */
#define FACE_CAMP_WOMAN 0x16   /* ... a woman in a light one, glasses on both */
#define FACE_BEAST   0x58   /* MegaMan in Gregar's BeastOut */

/* A townsperson's sprite in list 5 from their face, and the last face of
 * theirs: past it come the Navis, whose sprite in list 6 has its number */
#define BN6_TOWN_SPRITE 0x20
#define BN6_TOWN_FACES  0x36

#endif
