#ifndef COM34_H
#define COM34_H

#include "cOmGlass.h"

class cOm34 : public cOmGlass
{
public:
    cOm34();
    virtual ~cOm34();
    virtual int Initialize();
    virtual void Move();
};

#endif
