/* Another device's question for this one's ROMs (launcher_ask.c;
 * docs/engine/rom-sharing.md): BN6's chat box over whatever the player is
 * doing, Yes and No, the cursor on No. The game waits under it as it does
 * under Options, whose overlay it is (options.h, options_question_set).
 * game.h's launcher_share_frame drives it. */
#ifndef CW_LAUNCHER_ASK_H
#define CW_LAUNCHER_ASK_H

#include <stdio.h>

/* `shareask` in a headless run's state while it is up: wait before it
 * takes a press, yes or no under the cursor, over once nobody asks any
 * more. Reads only. */
void launcher_ask_describe(FILE *f);

#endif
