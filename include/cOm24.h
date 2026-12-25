#ifndef COM24_H
#define COM24_H

#include "cOmGlass.h"

class cOm24 : public cOmGlass
{
public:
    cOm24();
    virtual ~cOm24();
    virtual int Initialize();
    virtual void Move();
};

#endif
