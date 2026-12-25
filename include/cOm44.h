#ifndef COM44_H
#define COM44_H

#include "cOmScrfix.h"

class cOm44 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 5
    };

    cOm44();
    virtual ~cOm44();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
