/* Whether this build has the dev menu (SELECT+R): version.h's CW_DEV_MENU,
 * which the build writes 1 in a developer's own builds and 0 in what is
 * published (the Makefile's DEV_MENU, build.py's dev_menu();
 * docs/devtools/dev-menu.md, Development builds alone). A file of its own,
 * so that devtools.c leaves version.h, rewritten at every commit, alone. */
#include "devtools.h"

#include "rom_spare.h"
#include "version.h"   /* CW_DEV_MENU, from the build (Makefile) */

bool devtools_built(void) { return CW_DEV_MENU; }

void devtools_core_started(void) {
#ifndef CW_GPSP   /* (gpSP has its pages there) */
	if (devtools_built()) rom_spare_poison();
#endif
}
