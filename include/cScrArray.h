/* The objects of the scenery of the room. */
#ifndef CSCRARRAY_H
#define CSCRARRAY_H

#include "types.h"
#include "cObjBaseArray.h"

class cObj;

class cScrArray : public cObjPtrArrayWrapper {
public:
    cScrArray();
    void move();
    cObj *SearchScroll(unsigned long name); /* eight characters in one number; 0 = none */
    cObj *SearchScroll(const char *name) { return SearchScroll(nameToU64(name)); }

    /* GUESS: the name; the scenery gets dark or light again within so many frames */
    void setDarkWorld(int on, int time) {
        m_IsDark = on;
        m_DarkTimeMax = time;
        m_DarkTime = time;
    }

    u8 m_IsDark;       /* 0x04 */
    u8 m_DispSet;      /* 0x05 GUESS: which of two sets of pieces is shown, see objScroll::m_SetNo; 0: the first, 1: the second, else both */
    int m_DarkTimeMax; /* 0x08 */
    int m_DarkTime;    /* 0x0C */
    f32 m_SpeedRate;   /* 0x10 cEmManage::SetSpeedRate */
    /* size 0x14 or more */
};

extern cScrArray scrArray;

#endif
