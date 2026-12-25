#ifndef COL31_H
#define COL31_H

#include "cOmGlass.h"

class cOl31 : public cOmGlass
{
public:
    cOl31();
    virtual ~cOl31();
    virtual int Initialize();
    virtual void Move();
    virtual void callBreakSe();
};

#endif
