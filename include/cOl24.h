#ifndef COL24_H
#define COL24_H

#include "cOmDoor2.h"

class cOl24 : public cOmDoor2
{
public:
    cOl24();
    virtual ~cOl24();
    virtual int Initialize();
    virtual void Move();
};

#endif
