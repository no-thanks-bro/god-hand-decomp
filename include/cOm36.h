#ifndef COM36_H
#define COM36_H

#include "cOmScrfix.h"

class cOm36 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 5
    };

    cOm36();
    virtual ~cOm36();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
