#ifndef COL0A_H
#define COL0A_H

#include "cOmDoor2.h"

class cOl0a : public cOmDoor2
{
public:
    cOl0a();
    virtual ~cOl0a();
    virtual int Initialize();
    virtual void Move();
};

#endif
