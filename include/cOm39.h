#ifndef COM39_H
#define COM39_H

#include "cOmScrfix.h"

class cOm39 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 4
    };

    cOm39();
    virtual ~cOm39();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
