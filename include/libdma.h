/* The parts of Sony's DMA library that the game uses. */
#ifndef LIBDMA_H
#define LIBDMA_H

#include "types.h"

struct sceDmaChan;

/* the channel of GIF, and the bit of an address that lies in the scratchpad */
#define SCE_DMA_GIF ((sceDmaChan *)0x1000A000)
#define SCE_DMA_SPR 0x80000000

extern "C" {
int sceDmaReset(int mode);
int sceDmaSync(sceDmaChan *d, int mode, int timeout);
void sceDmaSend(sceDmaChan *d, void *tag);
void resetVif0(); /* GUESS: the name; also the vector unit VU0 */
}

#endif
