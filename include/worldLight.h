/* The light of a room. */
#ifndef WORLDLIGHT_H
#define WORLDLIGHT_H

#include "types.h"

/* GUESS: the name */
struct WORLD_LIGHT_WORK {
    u8 m_BgR; /* 0x0 the colour behind the picture */
    u8 m_BgG; /* 0x1 */
    u8 m_BgB; /* 0x2 */
};

extern WORLD_LIGHT_WORK World_light_work;

#endif
