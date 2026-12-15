/* Only the player's own active Wi-Fi link. No discovery, names or
 * hardware addresses. The optional address is for binding the phone
 * button on the same local link, in host order. */
#ifndef CW_PLATFORM_RADIO_H
#define CW_PLATFORM_RADIO_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

int platform_radio(uint32_t *address);  /* 0 unknown/off, 1..3 signal */
bool radio_listen(char *url, size_t size);
enum { RADIO_CLOSED = -1, RADIO_IDLE, RADIO_JOIN, RADIO_PULSE };
int radio_poll(void);
void radio_close(void);
#endif
