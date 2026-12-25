/* Gates that move up or down. */
#ifndef COMDOOR2_H
#define COMDOOR2_H

#include "types.h"
#include "cOmBase.h"
#include "cOmSub.h"
#include "vec.h"

class cCollisionScrollBox;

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

    cVec m_Size;                         /* 0x600: of the collision */
    cOmSub m_Sub;                        /* 0x610: the movement */
    f32 m_OpenHeight;                    /* 0x770: how far it moves */
    u8 m_IsOpen;                         /* 0x774 */
    eOpenType m_OpenType;                /* 0x778 */
    cCollisionScrollBox *m_pObjColl;     /* 0x77C */
    /* size 0x780 */
};

#endif
