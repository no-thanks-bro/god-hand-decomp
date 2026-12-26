/* The textures that are in the memory of the GS. */
#ifndef TEXTURE_H
#define TEXTURE_H

#include "types.h"

/* GUESS: the name of the class; the variable has its name from the game */
class cVram {
public:
    void roomInit();
    int load(const void *pTim2, int type); /* the number of the picture, it is loaded if it is not there. GUESS: the name, and what type means */
    u64 getTex0(int no);             /* the register TEX0 of a picture for this frame. GUESS: the name */

    u8 field_0x00[0x3DC88]; /* 0x00000 */
    u64 m_Tex0[1][2];       /* 0x3DC88: for even and odd frames. ? how many */
};
extern cVram cVram_work;

void getTex0Size(const u64 *pTex0, int *pWidth, int *pHeight);

#endif
