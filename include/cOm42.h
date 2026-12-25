#ifndef COM42_H
#define COM42_H

#include "cOmScrfix.h"

class cOm42 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm42();
    virtual ~cOm42();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
