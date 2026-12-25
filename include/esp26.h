#ifndef ESP26_H
#define ESP26_H

#include "types.h"
#include "espWork.h"

/* An effect that is put on the ground below the place where it was made. */
class esp26 : public espBase
{
public:
    esp26();
    virtual ~esp26() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    /* size 0x2B0 */
};

#endif
