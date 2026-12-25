#ifndef COM30_H
#define COM30_H

#include "cOmGlass.h"

class cOm30 : public cOmGlass
{
public:
    cOm30();
    virtual ~cOm30();
    virtual int Initialize();
    virtual void Move();
};

#endif
