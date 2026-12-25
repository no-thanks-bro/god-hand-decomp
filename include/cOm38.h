#ifndef COM38_H
#define COM38_H

#include "cOmScrfix.h"

class cOm38 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm38();
    virtual ~cOm38();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
