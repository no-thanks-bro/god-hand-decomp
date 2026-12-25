#ifndef COL1D_H
#define COL1D_H

#include "cOmDoor2.h"

class cOl1d : public cOmDoor2
{
public:
    cOl1d();
    virtual ~cOl1d();
    virtual int Initialize();
    virtual void Move();
};

#endif
