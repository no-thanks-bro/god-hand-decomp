#ifndef COM35_H
#define COM35_H

#include "cOmGlass.h"

class cOm35 : public cOmGlass
{
public:
    cOm35();
    virtual ~cOm35();
    virtual int Initialize();
    virtual void Move();
};

#endif
