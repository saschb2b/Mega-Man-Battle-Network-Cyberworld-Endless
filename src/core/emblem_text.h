#ifndef CW_EMBLEM_TEXT_H
#define CW_EMBLEM_TEXT_H
/* The chip on an Emblem's card, 0 where a face is on it (FACE_*, else
 * FACE_NONE), and what MegaMan remembers of the day */
int emblem_subject(int id);
int emblem_face(int id);
const char *emblem_memory(int id);
#endif
