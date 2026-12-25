#ifndef COM56_H
#define COM56_H

#include "cOmBase.h"

class cOm56 : public cOmBase
{
public:
    cOm56();
    virtual ~cOm56();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_die();
};

#endif
