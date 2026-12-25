#ifndef COM19_H
#define COM19_H

#include "cOmScrfix.h"

class cOm19 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 5
    };

    cOm19();
    virtual ~cOm19();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
