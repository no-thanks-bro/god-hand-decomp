#ifndef COM26_H
#define COM26_H

#include "cOmGlass.h"

class cOm26 : public cOmGlass
{
public:
    cOm26();
    virtual ~cOm26();
    virtual int Initialize();
    virtual void Move();
};

#endif
