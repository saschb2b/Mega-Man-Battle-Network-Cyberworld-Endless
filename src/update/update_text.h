/* The updater's words (update_text.c): Options' Updates lines and their
 * notes, the title's note beside the version, and settings.ini's comment,
 * in the plain style of the game's menus (docs/voice/rules.md), apart
 * from the logic that decides when they show (update.c). */
#ifndef CW_UPDATE_TEXT_H
#define CW_UPDATE_TEXT_H

typedef enum {
	UW_ROW,            /* the switch's line */
	UW_ON_NOTE,        /* ... its notes */
	UW_OFF_NOTE,
	UW_GET,            /* the update's line, a version after it */
	UW_INSTALL_NOTE,   /* ... its notes, by the way this copy updates (UpdateWay) */
	UW_PAGE_NOTE,
	UW_RELEASES_NOTE,
	UW_ITCH_NOTE,
	UW_STORE_NOTE,
	UW_INSTALL_END_NOTE,   /* ... where the game ends without starting it (the 3DS's .3dsx), */
	UW_GETTING_END_NOTE,   /* ... and while it downloads there */
	UW_GETTING_NOTE,   /* ... while it downloads */
	UW_READY_NOTE,     /* ... once it is in place (on Android, with Android's installer) */
	UW_FAILED,         /* ... the line's value after a failed download, */
	UW_FAILED_NOTE,    /* ... and its note */
	UW_NEW,            /* the title's note beside the version: the new one after it */
	UW_HINT,           /* ... and once the menu shows, the title's key hint: SELECT: Update */
	UW_BOX_TITLE,      /* the update box (options_news.c): its band */
	UW_BOX_NEWS,       /* ... the head over its changes, the version after it */
	UW_BOX_NONE,       /* ... its window where the release has no changes */
	UW_BOX_SCROLL,     /* ... its band's hint, Up and Down's */
	UW_BOX_PICTURE,    /* ... or SELECT's, where the page has a picture */
	UW_BTN_UPDATE,     /* ... its buttons, by the way this copy updates: the game itself */
	UW_BTN_DOWNLOAD,   /* ... the .deb package */
	UW_BTN_LATER,      /* ... and the other */
	UW_BOX_ITCH,       /* ... or what it says where it can do nothing, OK beside it */
	UW_BOX_RELEASES,
	UW_BOX_STORE,
	UW_OK,
	UW_UPDATED,        /* the title's note, the first start after an update went in: the version after it */
	UW_MISSED,         /* ... where it did not go in: that version before it */
	UW_MISSED_NOTE,    /* Options' update line's note, found again after that */
	UW_BTN_CODE,       /* the box's button where the update is on the releases page: its QR code, */
	UW_CODE_NOTE,      /* ... and the words under the code */
	/* Package, browser handoff and download progress in the update box */
	UW_DEB_NOTE,
	UW_DEB_GETTING,
	UW_DEB_HIDDEN,
	UW_DEB_SAVED,
	UW_DEB_READY,
	UW_DEB_OPEN,
	UW_DEB_VALUE,
	UW_DEB_LINE,
	UW_BTN_SITE,
	UW_BTN_HIDE,
	UW_BTN_BACK,
	UW_BTN_CLOSE,
	UW_BTN_OPEN,
	UW_BTN_RETRY,
	UW_COPY_LINK,
	UW_PAGE_SENT,
	UW_PAGE_FAILED,
	UW_LINK_COPIED,
	UW_LINK_FAILED,
	UW_PAGE_HELP,
	UW_PAGE_FALLBACK,
	UW_PAGE_PASTE,
	UW_PAGE_SCAN,
	UW_DOWNLOADING,
	UW_INSTALLING,
	UW_STOPPED,
	UW_FAIL_TRANSFER,
	UW_FAIL_WRITE,
	UW_FAIL_CHECK,
	UW_FAIL_MISSING,
	UW_COUNT
} UpdateWord;

const char *update_word(UpdateWord w);
/* settings.ini's comment before the updates line, where one is added */
const char *update_setting_note(void);
/* ... before the update_offered line */
const char *update_offered_note(void);
/* ... before the update_pending line */
const char *update_pending_note(void);

#endif
