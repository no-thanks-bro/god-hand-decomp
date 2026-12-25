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

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_OPEN = 1,
        R0_CLOSE = 2,
        R0_DIE = 3
    };

    /* values of m_Rno1 in R0_open and R0_close */
    enum {
        MOVE_INIT = 0,
        MOVE_WAIT = 1 /* until m_Sub has arrived */
    };

    cOmDoor2();
    virtual ~cOmDoor2();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_open();
    void R0_close();
    void R0_die();
    void setObjCollision();
    void releaseObjCollision();
    void setOpen();
    void setClose();
    void setOpenFix();  /* open at once */
    void setCloseFix(); /* closed at once */
    void setOpenHeight(f32 height);
    u8 isOpen();
    u8 isMove();
    void setOpenType(eOpenType type);

    cVec m_Size;                         /* 0x600: of the collision */
    cOmSub m_Sub;                        /* 0x610: the movement */
    f32 m_OpenHeight;                    /* 0x770: how far it moves */
    u8 m_IsOpen;                         /* 0x774 */
    u8 m_IsMove;                         /* 0x775 */
    eOpenType m_OpenType;                /* 0x778 */
    cCollisionScrollBox *m_pObjColl;     /* 0x77C */
    /* size 0x780 */
};

#endif
