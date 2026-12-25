#ifndef COM58_H
#define COM58_H

#include "cOmBase.h"

class cOm58 : public cOmBase
{
public:
    cOm58();
    virtual ~cOm58();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_die();
};

#endif
