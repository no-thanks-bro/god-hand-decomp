/* The objects of the scenery of the room. */
#ifndef CSCRARRAY_H
#define CSCRARRAY_H

#include "types.h"
#include "cObjBaseArray.h"

class cObj;

class cScrArray {
public:
    void move();
    cObj *SearchScroll(unsigned long name); /* eight characters in one number; 0 = none */
    cObj *SearchScroll(const char *name) { return SearchScroll(nameToU64(name)); }

    cObjBaseArray::LIST *m_pList; /* 0x00 */
    u8 field_0x04;                /* 0x04 */
    int field_0x08;               /* 0x08 */
    int field_0x0c;               /* 0x0C */
    f32 m_SpeedRate;              /* 0x10 cEmManage::SetSpeedRate */
    /* size 0x14 or more */
};

extern cScrArray scrArray;

#endif
