/* Doors that turn on their hinges and can be broken. */
#ifndef COMDOOR_H
#define COMDOOR_H

#include "types.h"
#include "cOmBase.h"
#include "cScrPiece.h"
#include "vec.h"

class cCollisionScrollBox;
class cDamageTake;
class cObj;

/* GUESS: the names of the values */
enum eDoorOpenKind {
    DOOR_OPEN_MINUS, /* the angle gets smaller */
    DOOR_OPEN_PLUS
};

class cOmDoor : public cOmBase {
public:
    /* the numbers of the bits in m_DoorFlag */
    enum eDoorFlag {
        DOOR_FLAG_OPEN = 0,
        DOOR_FLAG_LOCK = 1 /* setOpen and setClose do nothing */
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_DAMAGE = 1, /* hit, but not broken */
        R0_BREAK = 2,  /* the pieces fly, then they fade */
        R0_DIE = 3
    };

    /* values of m_Rno1 in R0_damage */
    enum {
        DAMAGE_INIT = 0,
        DAMAGE_WAIT = 1
    };

    /* values of m_Rno1 in R0_wait */
    enum {
        R1_IDLE = 0, /* waits for somebody who pushes it, or closes behind everybody */
        R1_OPEN = 1,
        R1_CLOSE = 2
    };

    /* values of m_Rno1 in R0_break */
    enum {
        BREAK_INIT = 0,
        BREAK_FLY = 1,
        BREAK_FADE = 2,
        BREAK_END = 3
    };

    /* the layers of the meshes, and their numbers */
    enum {
        LAYER_WHOLE = 0,
        LAYER_BROKEN = 0x40,
        MESH_WHOLE = 0,
        MESH_BROKEN = 1
    };

    cOmDoor();
    virtual ~cOmDoor();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R1_idle();
    void R1_open();
    void R1_close();
    void R0_damage();
    void R0_break();
    void R0_die();
    void setPiece(int no, const cVec &speed, const cVec &rotSpeed);
    void setAllPiece();
    virtual void setBreak();
    void setOpen(eDoorOpenKind kind, bool now);
    void setClose(bool now);
    void setLock(bool lock);
    void setObjCollision();
    void releaseObjCollision();
    void checkTouch(); /* who touches the door, and for how long */

    cDamageTake *m_pDamageTake;          /* 0x600 */
    cVec m_Size;                         /* 0x610: of the collision */
    u32 m_DoorFlag;                      /* 0x620: eDoorFlag */
    s8 m_PieceNum;                       /* 0x624 */
    cScrPiece *m_pPiece;                 /* 0x628: in the derived class */
    s16 m_Timer;                         /* 0x62C: frames, of the states damage and break */
    u8 field_0x62e[0x2];                 /* 0x62E */
    s16 m_TouchCount;                    /* 0x630: frames in a row */
    cObj *m_pTouchObj;                   /* 0x634: who touches it */
    f32 m_CloseAng;                      /* 0x638: m_Rot.y before it was opened */
    u8 field_0x63c[0x4];                 /* 0x63C */
    f32 m_OpenAng;                       /* 0x640: m_Rot.y when it is open */
    cCollisionScrollBox *m_pObjColl;     /* 0x644 */
    /* size 0x650 */
};

#endif
