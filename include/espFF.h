#ifndef ESPFF_H
#define ESPFF_H

#include "espWork.h"

/* Does nothing of its own; createEsp does not know it. */
class espFF : public espBase {
public:
    virtual ~espFF();
    virtual void Move();
    /* size 0x2B0 or more */
};

#endif
