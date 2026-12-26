/* Text on the picture. */
#ifndef ESP01_H
#define ESP01_H

#include "types.h"

/* the size of a letter comes first */
void printf(int width, int height, int x, int y, int a, int b, const char *format, ...);
void Moji_size_set(u8 width, u8 height); /* 0: the usual size */
void printf(int x, int y, int a, int b, const char *format, ...);

#endif
