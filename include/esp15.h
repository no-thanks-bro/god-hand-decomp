#ifndef ESP15_H
#define ESP15_H

#include "types.h"
#include "espWork.h"

/* An effect that is drawn in front of everything, at its place on the screen. */
class esp15 : public espBase
{
public:
    virtual ~esp15() {}
    esp15();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();
    /* size 0x2B0 or more */
};

#endif
