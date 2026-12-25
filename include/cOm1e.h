#ifndef COM1E_H
#define COM1E_H

#include "cOmScrfix.h"

class cOm1e : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 4
    };

    cOm1e();
    virtual ~cOm1e();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
