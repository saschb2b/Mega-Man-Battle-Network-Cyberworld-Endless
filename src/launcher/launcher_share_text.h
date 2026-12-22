/* The words of the ROMs' copy between two devices (launcher_share_text.c),
 * apart from the logic that says when. */
#ifndef CW_LAUNCHER_SHARE_TEXT_H
#define CW_LAUNCHER_SHARE_TEXT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "rom_share.h"

/* The device lacking ROMs: the offer (its button and note), the wait for
 * the other player, the copy, and how one ended ("" where it is whole) */
void copy_button_text(const char *name, char *out, size_t n);
void copy_offer_text(const char *name, char *out, size_t n);
void copy_asking_text(const char *name, char *out, size_t n);
void copy_coming_text(const char *name, int percent, char *out, size_t n);
void copy_end_text(ShareTakeState end, const char *name, char *out, size_t n);

/* The device with them: the switch's note (`name` how others see it, NULL
 * while off), the port taken, the copy out and its end */
void share_switch_text(const char *name, char *out, size_t n);
void share_port_text(int port, char *out, size_t n);
void share_sending_text(const char *name, int percent, char *out, size_t n);
void share_sent_text(const char *name, bool whole, char *out, size_t n);
void share_unread_text(char *out, size_t n);
/* The question's words in BN6's chat box, under the other device's name */
typedef enum { ASK_WANTS, ASK_GONE, ASK_YES, ASK_NO, ASK_OK } ShareAskWord;
const char *share_ask_word(ShareAskWord w);
/* settings.ini's comment over the line */
const char *share_setting_note(void);

#endif
