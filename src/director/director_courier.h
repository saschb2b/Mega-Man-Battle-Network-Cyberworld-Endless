/* The courier in Lan's HP, the director's part (director_courier.c,
 * docs/world/home/lans-hp.md piece 2, issue #108). */
#ifndef CW_DIRECTOR_COURIER_H
#define CW_DIRECTOR_COURIER_H

/* His script setting its heard flag, even on a repeat visit. */
void home_courier_heard(void);
void home_requests_open(unsigned posted);

/* As home's places are installed, the askers' flags set: what the town
 * holds for this visit, from the run's state (the same at a CONTINUE).
 * Then each frame at home: whether any of it still waits, his flag and
 * his words as it stands. */
void home_courier_visit(void);
void home_courier_frame(void);
/* Rewrite the courier's text archive on the next free frame (e.g. after a
 * Bring request's Pack chips change during the same visit, issue #1097). */
void home_courier_refresh(void);

#endif
