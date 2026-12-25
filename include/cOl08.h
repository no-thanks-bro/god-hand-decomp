#ifndef COL08_H
#define COL08_H

#include "cOmGlass.h"

class cOl08 : public cOmGlass
{
public:
    cOl08();
    virtual ~cOl08();
    virtual int Initialize();
    virtual void Move();
    virtual void callBreakSe();
};

#endif
