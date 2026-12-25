#ifndef COM21_H
#define COM21_H

#include "cOmBase.h"

class cOm21 : public cOmBase
{
public:
    virtual ~cOm21();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_die();
};

#endif
