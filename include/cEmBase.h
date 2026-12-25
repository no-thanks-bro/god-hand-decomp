#ifndef CEMBASE_H
#define CEMBASE_H

#include "types.h"
#include "cGameObj.h"
#include "vec.h"

class cIDBase;

/* an enemy */
class cEmBase : public cGameObj {
public:
    cEmBase();
    virtual ~cEmBase();
    virtual int vfunc_19(int, int);
    virtual void Trans_Extra();
    bool checkDeadFlag();
    virtual void vfunc_20() = 0;
    virtual int vfunc_21(int, int, int, int);
    virtual int vfunc_22();
    virtual int vfunc_23();
    virtual int vfunc_24();
    virtual int vfunc_25();
    virtual int vfunc_26();
    virtual void StartAction();
    virtual int vfunc_28();

    u32 field_0x5b0;      /* 0x5B0 */
    int field_0x5b4;      /* 0x5B4 */
    u32 field_0x5b8;      /* 0x5B8 ? */
    u8 field_0x5bc[0x4];  /* 0x5BC */
    cVec field_0x5c0[2];  /* 0x5C0 */
    f32 field_0x5e0[4];   /* 0x5E0 ? */
    int field_0x5f0;      /* 0x5F0 */
    int field_0x5f4;      /* 0x5F4 ? */
    u8 field_0x5f8[0x8];  /* 0x5F8 */
    f32 field_0x600[4];   /* 0x600 ? */
    int field_0x610;      /* 0x610 ? */
    u8 field_0x614;       /* 0x614 */
    u8 field_0x615;       /* 0x615 */
    u8 field_0x616;       /* 0x616 */
    u8 field_0x617;       /* 0x617 */
    f32 field_0x618;      /* 0x618 */
    u8 field_0x61c[0x4];  /* 0x61C */
    u8 field_0x620;       /* 0x620 */
    u8 field_0x621;       /* 0x621 ? */
    u8 field_0x622;       /* 0x622 */
    u8 field_0x623;       /* 0x623 */
    int field_0x624;      /* 0x624 ? */
    int field_0x628;      /* 0x628 ? */
    u16 field_0x62c;      /* 0x62C */
    u16 field_0x62e;      /* 0x62E ? */
    f32 field_0x630;      /* 0x630 ? */
    f32 field_0x634;      /* 0x634 ? */
    f32 field_0x638;      /* 0x638 ? */
    f32 field_0x63c;      /* 0x63C ? */
    u16 m_DeadFlagNo;     /* 0x640: the number of its flag in g_RoomSave, 0xFF = none (checkDeadFlag) */
    u8 field_0x642[0x2];  /* 0x642 */
    f32 field_0x644;      /* 0x644 */
    u8 field_0x648[0x8];  /* 0x648 */
    cVec field_0x650;     /* 0x650 */
    cIDBase *field_0x660; /* 0x660 */
    /* size 0x670 */
};

#endif
