/* The four bays of the NetCafe bookcase. World coordinates. */
#ifndef CW_CAFE_BOOKS_H
#define CW_CAFE_BOOKS_H

#include <stdbool.h>

const char *cafe_books_label(int x, int y);
bool cafe_books_check(int x, int y);

#endif
