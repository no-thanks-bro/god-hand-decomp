#ifndef COL06_H
#define COL06_H

#include "cOmGlass.h"

class cOl06 : public cOmGlass
{
public:
    cOl06();
    virtual ~cOl06();
    virtual int Initialize();
    virtual void Move();
    virtual void callBreakSe();
};

#endif
