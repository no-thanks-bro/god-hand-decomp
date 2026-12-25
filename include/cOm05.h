#ifndef COM05_H
#define COM05_H

#include "cOmScrfix.h"

class cOm05 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm05();
    virtual ~cOm05();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
