/* Size and place of the picture on the screen. */
#ifndef DISPLAY_H_
#define DISPLAY_H_

#include "types.h"

extern int DISPLAY_W;
extern int DISPLAY_H;
extern f32 DISPLAY_WF; /* the same as numbers with a point. GUESS: the names */
extern f32 DISPLAY_HF;
extern int DISPLAY_TOP; /* GUESS: the name; first line of the picture in the coordinates of the GS: 0x800 - half the height */
extern f32 DISPLAY_SCALE_Y; /* GUESS: the name; the height of the picture against the usual one */

#endif
