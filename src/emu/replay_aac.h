#ifndef CW_REPLAY_AAC_H
#define CW_REPLAY_AAC_H

#include <stddef.h>
#include <stdint.h>

typedef struct ReplayAac ReplayAac;
typedef int (*ReplayPacket)(void *context, uint8_t *out, size_t room);
#ifdef __ANDROID__
ReplayAac *replay_aac_open(const uint8_t *config, unsigned n, unsigned delay);
int replay_aac_read(ReplayAac *a, ReplayPacket packet, void *context, int16_t *pcm);
void replay_aac_close(ReplayAac *a);
#else
static inline ReplayAac *replay_aac_open(const uint8_t *config, unsigned n, unsigned delay) { return NULL; }
static inline int replay_aac_read(ReplayAac *a, ReplayPacket packet, void *context, int16_t *pcm) { return -1; }
static inline void replay_aac_close(ReplayAac *a) {}
#endif
#endif
