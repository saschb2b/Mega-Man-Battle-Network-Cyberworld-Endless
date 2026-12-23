/* The steel cubes of Robot Control's firestorm on a layer (net_firestorm.c),
 * for net_games.c and the storm itself (src/layer/firestorm.c). */
#ifndef CW_NET_FIRESTORM_H
#define CW_NET_FIRESTORM_H

/* Up to `want` cubes into layer.game, spread along the way, each on a panel
 * walled off (C_SOLID); its `dir` the side behind it as the fire flies */
void ng_place_firestorm(int want);
/* The cube whose storm MegaMan sets off from panel (x, y), a few steps'
 * walk from its lee; -1 none */
int layer_fire_near(int x, int y);

#endif
