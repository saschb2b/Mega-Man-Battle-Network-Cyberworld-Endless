/* Judge Tree Comp 3's tree and console, behind a generated rim. */
#ifndef CW_JUDGE_TREE_H
#define CW_JUDGE_TREE_H

#include "netmap.h"

typedef struct JudgeTree JudgeTree;

/* The first group on the map's front plane, down to its first empty
 * row. Free the result with free. */
JudgeTree *judge_tree_learn(const AreaSrc *a);

/* One tree where a straight back edge faces enough empty space for the
 * entire piece. Both planes of every occupied tile stay as they were. */
bool judge_tree_place(const JudgeTree *tree, const NetLayout *lay, uint16_t *map, int tw, int th);

#endif
