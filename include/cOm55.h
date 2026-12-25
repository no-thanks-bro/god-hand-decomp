#ifndef COM55_H
#define COM55_H

#include "cOmBase.h"

class cCollisionScrollBox;

class cOm55 : public cOmBase
{
public:
    cOm55();
    virtual ~cOm55();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_die();

    cCollisionScrollBox *m_pObjColl; /* 0x600 */
    /* size 0x610 */
};

#endif
