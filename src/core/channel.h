/* The build's channel: a release's, or a nightly's (build.py nightly, its
 * version ending in .nightly, built each night from dev by
 * .github/workflows/nightly.yml; docs/engine/nightly.md). A nightly keeps
 * its saves apart from a release's: its own data folder, its own saves'
 * copy, so a run of the newer format never meets the release's build. */
#ifndef CW_CHANNEL_H
#define CW_CHANNEL_H

#include "channel_build.h"   /* CW_NIGHTLY, from the build (Makefile, Android's CMake) */

#if CW_NIGHTLY
#define CHANNEL_NIGHTLY 1
/* (after the data folder's and the saves' copy's names) */
#define CHANNEL_SUFFIX "-nightly"
#else
#define CHANNEL_NIGHTLY 0
#define CHANNEL_SUFFIX ""
#endif

#endif
