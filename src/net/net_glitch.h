/* The run's Glitch layer in the generator (net_glitch.c), for net_gen.c. */
#ifndef CW_NET_GLITCH_H
#define CW_NET_GLITCH_H

/* A Glitch layer's copy at its heart: the farthest end of its detours, or
 * the next room of `order` (*next on) where it has none so long */
void ng_place_copy(const int *order, int n, int *next);
/* A Glitch layer's data pulled from deeper in the Net, by how far off the
 * way each lies (NetObj.deep), once all stands */
void ng_glitch_deep(void);

#endif
