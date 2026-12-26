/* A box that stands in any direction. GUESS: the names of this file; the game has none for them */
#ifndef OBB_H
#define OBB_H

#include "types.h"
#include "vec.h"

struct cObb {
    cVec m_Center; /* 0x00 */
    cMatrix m_Rot; /* 0x10 the rows are its three axes */
    cVec m_Half;   /* 0x50 from the center to the faces */
    /* size 0x60 */
};

int ObbCheckObb(const cObb &a, const cObb &b, f32 *pDist); /* do they touch? pDist: how far the centers have to be apart */
void ObbGetNearestPos(const cVec &pos, const cObb &box, cVec &nearest); /* the point of the box that is nearest to pos */

#endif
