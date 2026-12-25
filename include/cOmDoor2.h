/* Gates that move up or down. */
#ifndef COMDOOR2_H
#define COMDOOR2_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cCollisionUnit;

class cOmDoor2 : public cOmBase
{
public:
    /* GUESS: the names of the values */
    enum eOpenType {
        OPEN_UP,
        OPEN_DOWN
    };

    cOmDoor2();
    virtual ~cOmDoor2();
    virtual int Initialize();
    virtual void Move();
    void setObjCollision();
    void releaseObjCollision();
    void setOpen();
    void setClose();
    void setOpenFix();  /* open at once */
    void setCloseFix(); /* closed at once */
    void setOpenHeight(f32 height);
    void setOpenType(eOpenType type);

    cVec m_Size;                /* 0x600: of the collision */
    u8 field_0x610[0x160];      /* 0x610 */
    f32 m_OpenHeight;           /* 0x770: how far it moves */
    u8 m_IsOpen;                /* 0x774 */
    eOpenType m_OpenType;       /* 0x778 */
    cCollisionUnit *m_pObjColl; /* 0x77C */
    /* size 0x780 */
};

#endif
