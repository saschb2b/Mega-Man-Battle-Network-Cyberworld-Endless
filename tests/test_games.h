/* Part of test_core. `weekly` is the switch behind its save_slot_weekly().
 * Return the number of failed checks of the areas' games. */
#ifndef CW_TEST_GAMES_H
#define CW_TEST_GAMES_H
#include <stdbool.h>
#include "net.h"
int test_games(const LayerKit *kit, bool *weekly);
/* ... and of ChargeMan's train */
int test_train(const LayerKit *kit);
#endif
