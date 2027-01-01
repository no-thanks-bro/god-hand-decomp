/* A lever: it moves between two angles, and a door that is connected with it opens and closes. */
#ifndef COM4F_H
#define COM4F_H

#include "types.h"
#include "cOmBase.h"
#include "cOmSub.h"
#include "vec.h"

class cDamageGive;
class cDamageTake;
class cOm5f;
class cOmDoor2;

class cOm4f : public cOmBase {
public:
    enum {
        R0_WAIT,
        R0_OPEN,
        R0_CLOSE,
        R0_DIE
    };
    /* values of m_Rno1 in R0_open and R0_close */
    enum {
        MOVE_INIT,
        MOVE_WAIT,
        MOVE_MOVE,
        MOVE_END
    };

    cOm4f();
    virtual ~cOm4f();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_open();
    void R0_close();
    void R0_die();
    static void actOpen(cOm4f *pObj); /* the player pulls it */
    static void actClose(cOm4f *pObj);
    void startEvent(); /* the camera looks at it */
    void endEvent();
    void moveDoor(); /* the door follows the lever */
    void setOpen();
    void setClose();
    void setOpenFix(); /* at once, without moving */
    void setCloseFix();
    bool isOpen();
    bool isActive(); /* it moves */
    void setEventMode(bool on); /* the camera shows it while it moves, everything else stands still */
    void setLock(bool on); /* setOpen and setClose do nothing */
    void connectDoor(cOm5f *pDoor);
    void setOpenCloseRot(f32 open, f32 close);
    virtual cVec *getHitCheckPos() { return &m_HitCheckPos; }
    virtual cVec *getLockOnPos() { return &m_HitCheckPos; }

    cOmSub m_Sub;               /* 0x600 */
    bool m_Active;              /* 0x760 */
    bool m_Open;                /* 0x761 */
    bool m_Lock;                /* 0x762 */
    bool m_EventMode;           /* 0x763 */
    cDamageTake *m_pDamageTake; /* 0x764 */
    cDamageGive *m_pDamageGive; /* 0x768 never made */
    cVec m_HitCheckOfs;         /* 0x770 m_HitCheckPos without the place of the lever */
    cVec m_HitCheckPos;         /* 0x780 */
    cOmDoor2 *m_pDoor;          /* 0x790 */
    f32 m_OpenRot;              /* 0x794 */
    f32 m_CloseRot;             /* 0x798 */
    s16 m_Timer;                /* 0x79C */
    /* size 0x7A0 */
};

#endif
