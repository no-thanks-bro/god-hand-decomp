/* The ways to mix a picture with what is behind it, as a register of the GS. */
#ifndef ALPHAREG_H
#define ALPHAREG_H

#include "types.h"

void putAlphaReg(u64 *&p, u8 mode); /* writes SCE_GS_ALPHA_1 into a packet, p goes on behind it; mode: espBase::eBlend. GUESS: the name */

#endif
