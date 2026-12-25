#ifndef COL32_H
#define COL32_H

#include "cOmScrfix.h"

class cOl32 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 1
    };

    cOl32();
    virtual ~cOl32();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
