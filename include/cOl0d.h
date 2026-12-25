#ifndef COL0D_H
#define COL0D_H

#include "cOmDoor2.h"

class cOl0d : public cOmDoor2
{
public:
    cOl0d();
    virtual ~cOl0d();
    virtual int Initialize();
    virtual void Move();
};

#endif
