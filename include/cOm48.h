#ifndef COM48_H
#define COM48_H

#include "cOmScrfix.h"

class cOm48 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 20
    };

    cOm48();
    virtual ~cOm48();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
