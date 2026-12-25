#ifndef COL07_H
#define COL07_H

#include "cOmGlass.h"

class cOl07 : public cOmGlass
{
public:
    cOl07();
    virtual ~cOl07();
    virtual int Initialize();
    virtual void Move();
    virtual void callBreakSe();
};

#endif
