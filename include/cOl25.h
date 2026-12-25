#ifndef COL25_H
#define COL25_H

#include "cOmBase.h"

class cOl25 : public cOmBase
{
public:
    cOl25();
    virtual ~cOl25();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_die();
};

#endif
