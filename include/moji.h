/* Text on the picture, for tests. Nothing of it is shown in the finished game: isTextOff() always says so. */
#ifndef MOJI_H
#define MOJI_H

#include "types.h"

/* the size of a letter comes first */
void printf(int width, int height, int x, int y, int color, int type, const char *format, ...);
void printf(int x, int y, int color, int type, const char *format, ...);
/* x and y count letters. color: 0 to 15, bit 3: in front of everything; or the colour itself */
void DebugPrintf(s16 x, s16 y, int color, const char *format, ...);
void Moji_size_set(u8 width, u8 height); /* 0: the usual size */

void initMoji();

#endif
