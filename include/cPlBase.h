#ifndef CPLBASE_H
#define CPLBASE_H

#include "types.h"
#include "cGameObj.h"

/* the player */
class cPlBase : public cGameObj {
public:
    cPlBase();
    virtual ~cPlBase();
    virtual void Move();
    virtual int Initialize();
    /* size 0x5B0 */
};

#endif
