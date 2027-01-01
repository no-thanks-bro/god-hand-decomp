/* Packets that are written value by value, p moving on: used where the screen is copied. GUESS: all names */
#ifndef ESPPACKET_H
#define ESPPACKET_H

#include "display.h"
#include "packet.h"

/* two commands for VIF1 as one value */
#define VIF1_PAIR(first, second) ((u64)(u32)(first) | (u64)(u32)(second) << 32)

/* p is where the packet goes on */
#define PUT(p, value)                                                                                      \
    {                                                                                                      \
        *p = value;                                                                                        \
        p++;                                                                                               \
    }

#define PUT_REG(p, value, no)                                                                              \
    {                                                                                                      \
        PUT(p, value);                                                                                     \
        PUT(p, no);                                                                                        \
    }

/* back to the usual picture */
#define PUT_RESTORE(p)                                                                                     \
    {                                                                                                      \
        *p++ = 0;                                                                                          \
        *p++ = VIF1_PAIR(VIF1_NOP, VIF1_DIRECT | 4);                                                       \
        *p++ = SCE_GIF_SET_TAG(3, 1, 0, 0, SCE_GIF_PACKED, 1);                                             \
        *p++ = SCE_GIF_PACKED_AD;                                                                          \
        *p++ = SCE_GS_SET_FRAME(DISP_TEX_PAGE, DisplayW() / 64, SCE_GS_PSMCT32, 0);                        \
        *p++ = SCE_GS_FRAME_1;                                                                             \
        *p++ = SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 0);                                        \
        *p++ = SCE_GS_ZBUF_1;                                                                              \
        *p++ = 0;                                                                                          \
        *p++ = SCE_GS_TEXFLUSH;                                                                            \
    }

/* the start of a packet, with a tag for num registers */
#define PUT_START(p, num)                                                                                  \
    {                                                                                                      \
        p[1] = 0;                                                                                          \
        *(u32 *)p = DMA_TAG_CNT;                                                                           \
        p += 2;                                                                                            \
        PUT(p, 0);                                                                                         \
        PUT(p, VIF1_PAIR(VIF1_NOP, VIF1_DIRECT | (num + 1)));                                              \
        PUT(p, SCE_GIF_SET_TAG(num, 1, 0, 0, SCE_GIF_PACKED, 1));                                          \
        PUT(p, SCE_GIF_PACKED_AD);                                                                         \
    }

#endif
