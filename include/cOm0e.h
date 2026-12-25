#ifndef COM0E_H
#define COM0E_H

#include "cOmGlass.h"

class cOm0e : public cOmGlass
{
public:
    cOm0e();
    virtual ~cOm0e();
    virtual int Initialize();
    virtual void Move();
};

#endif
