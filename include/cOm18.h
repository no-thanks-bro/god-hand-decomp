#ifndef COM18_H
#define COM18_H

#include "cOmScrfix.h"

class cOm18 : public cOmScrfix
{
public:
    enum {
        PIECE_NUM = 6
    };

    cOm18();
    virtual ~cOm18();
    virtual int Initialize();
    virtual void Move();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 */
};

#endif
