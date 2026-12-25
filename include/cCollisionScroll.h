/* The collision of the scenery. */
#ifndef CCOLLISIONSCROLL_H
#define CCOLLISIONSCROLL_H

#include "types.h"

class cCollisionScroll {
public:
    cCollisionScroll();
    virtual ~cCollisionScroll();
    void SetCollEnable(u64 name, bool enable); /* the part of the scenery with this name, eight characters */
    void SetCollEnable(const char *name, bool enable);
    void SetLayerCollEnable(u8 layer, bool enable);
};

extern cCollisionScroll g_CollScr;

#endif
