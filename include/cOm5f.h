#ifndef COM5F_H
#define COM5F_H

#include "cOmDoor2.h"

class cOm5f : public cOmDoor2
{
public:
    cOm5f();
    virtual ~cOm5f();
    virtual int Initialize();
    virtual void Move();
};

#endif
