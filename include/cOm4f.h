/* A lever: it moves between two angles, and a door that is connected with it opens and closes. */
#ifndef COM4F_H
#define COM4F_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cDamageGive;
class cOm5f;
class cOmDoor2;

class cOm4f : public cOmBase
{
public:
    cOm4f();
    virtual ~cOm4f();
    virtual int Initialize();
    virtual void Move();
    void setOpen();
    void setClose();
    void setOpenFix(); /* at once, without moving */
    void setCloseFix();
    bool isOpen();
    bool isActive(); /* it moves */
    void setEventMode(bool on); /* the camera shows it while it moves, everything else stands still */
    void setLock(bool on); /* setOpen and setClose do nothing */
    void connectDoor(cOm5f *door);
    void setOpenCloseRot(f32 open, f32 close);
    virtual cVec *getHitCheckPos();
    virtual cVec *getLockOnPos();

    u8 field_0x600;           /* 0x600 ? */
    u8 field_0x601;           /* 0x601 ? */
    u8 field_0x602;           /* 0x602 ? */
    u8 field_0x603[0x1];      /* 0x603 */
    int field_0x604;          /* 0x604 ? */
    int field_0x608;          /* 0x608 ? */
    int field_0x60c;          /* 0x60C ? */
    int field_0x610[8];       /* 0x610 ? */
    int field_0x630;          /* 0x630 ? */
    int field_0x634;          /* 0x634 ? */
    int field_0x638;          /* 0x638 ? */
    int field_0x63c;          /* 0x63C ? */
    u8 field_0x640[0x10];     /* 0x640 */
    cVec field_0x650;         /* 0x650 ? */
    cVec field_0x660;         /* 0x660 ? */
    cVec field_0x670;         /* 0x670 ? */
    cVec field_0x680;         /* 0x680 ? */
    cVec field_0x690;         /* 0x690 ? */
    cVec field_0x6a0;         /* 0x6A0 ? */
    cVec field_0x6b0;         /* 0x6B0 ? */
    cVec field_0x6c0;         /* 0x6C0 ? */
    cVec field_0x6d0;         /* 0x6D0 ? */
    cVec field_0x6e0;         /* 0x6E0 ? */
    cVec field_0x6f0;         /* 0x6F0 ? */
    cVec field_0x700;         /* 0x700 ? */
    cVec field_0x710;         /* 0x710 ? */
    cVec field_0x720;         /* 0x720 ? */
    int field_0x730;          /* 0x730 ? */
    int field_0x734;          /* 0x734 ? */
    int field_0x738;          /* 0x738 ? */
    int field_0x73c;          /* 0x73C ? */
    u8 field_0x740[0x20];     /* 0x740 */
    bool m_Active;            /* 0x760 */
    bool m_Open;              /* 0x761 */
    bool m_Lock;              /* 0x762 */
    bool m_EventMode;         /* 0x763 */
    int field_0x764;          /* 0x764 */
    cDamageGive *field_0x768; /* 0x768 ? */
    u8 field_0x76c[0x4];      /* 0x76C */
    cVec field_0x770;         /* 0x770 ? */
    cVec m_HitCheckPos;       /* 0x780 ? */
    cOmDoor2 *field_0x790;    /* 0x790 */
    f32 m_OpenRot;            /* 0x794 */
    f32 m_CloseRot;           /* 0x798 */
    /* size 0x7A0 or more */
};

#endif
