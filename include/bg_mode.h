/* What stands behind the picture. */
#ifndef BG_MODE_H
#define BG_MODE_H

#include "types.h"

/* GUESS: the names of the values */
enum eBgMode {
    BG_MODE_NONE = 0, /* the last picture is not cleared */
    BG_MODE_COLOR = 1 /* each picture begins with one colour */
};

void Set_bg_mode(u32 mode, u8 r, u8 g, u8 b);

#endif
