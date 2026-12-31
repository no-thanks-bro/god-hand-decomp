/* Registers of the DMA controller and of the ways to the GS. */
#ifndef EEREGS_H
#define EEREGS_H

#include "types.h"

#define SPR 0x70000000 /* the scratchpad */

#define D1_CHCR ((volatile unsigned int *)0x10009000)
#define D1_MADR ((volatile unsigned int *)0x10009010)
#define D1_QWC  ((volatile unsigned int *)0x10009020)
#define D1_TADR ((volatile unsigned int *)0x10009030)
#define D8_CHCR ((volatile unsigned int *)0x1000D000) /* from the scratchpad */
#define D8_MADR ((volatile unsigned int *)0x1000D010)
#define D8_QWC  ((volatile unsigned int *)0x1000D020)
#define D8_SADR ((volatile unsigned int *)0x1000D080)
#define D9_CHCR ((volatile unsigned int *)0x1000D400) /* to the scratchpad */
#define D9_MADR ((volatile unsigned int *)0x1000D410)
#define D9_QWC  ((volatile unsigned int *)0x1000D420)
#define D9_SADR ((volatile unsigned int *)0x1000D480)
#define D_STAT  ((volatile unsigned int *)0x1000E010)
#define D_PCR   ((volatile unsigned int *)0x1000E020)

#define GIF_CTRL ((volatile unsigned int *)0x10003000)
#define VIF1_STAT ((volatile unsigned int *)0x10003C00)
#define VIF1_FBRST ((volatile unsigned int *)0x10003C10)
#define VIF1_FIFO ((volatile u128 *)0x10005000)

#endif
