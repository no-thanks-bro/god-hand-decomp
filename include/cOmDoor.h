/* Doors that turn on their hinges and can be broken. */
#ifndef COMDOOR_H
#define COMDOOR_H

#include "types.h"
#include "cOmBase.h"
#include "cScrPiece.h"
#include "vec.h"

class cCollisionScrollBox;
class cDamageTake;

/* GUESS: the names of the values */
enum eDoorOpenKind {
    DOOR_OPEN_MINUS, /* the angle gets smaller */
    DOOR_OPEN_PLUS
};

class cOmDoor : public cOmBase
{
public:
    /* the numbers of the bits in m_DoorFlag */
    enum eDoorFlag {
        DOOR_FLAG_OPEN = 0,
        DOOR_FLAG_LOCK = 1 /* setOpen and setClose do nothing */
    };

    cOmDoor();
    virtual ~cOmDoor();
    virtual int Initialize();
    virtual void Move();
    virtual void setBreak();
    void setOpen(eDoorOpenKind kind, bool now);
    void setClose(bool now);
    void setLock(bool lock);
    void setObjCollision();
    void releaseObjCollision();

    cDamageTake *m_pDamageTake;          /* 0x600 */
    cVec m_Size;                         /* 0x610: of the collision */
    u32 m_DoorFlag;                      /* 0x620: eDoorFlag */
    s8 m_PieceNum;                       /* 0x624 */
    cScrPiece *m_pPiece;                 /* 0x628: in the derived class */
    u16 field_0x62c;                     /* 0x62C */
    s16 field_0x630;                     /* 0x630 */
    int field_0x634;                     /* 0x634 */
    f32 m_CloseAng;                      /* 0x638: m_Rot.y before it was opened */
    u8 field_0x63c[0x4];                 /* 0x63C */
    f32 m_OpenAng;                       /* 0x640: m_Rot.y when it is open */
    cCollisionScrollBox *m_pObjColl;     /* 0x644 */
    /* size 0x650 */
};

#endif
