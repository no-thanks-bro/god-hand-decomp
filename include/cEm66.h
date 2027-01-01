/* A piece with cloth that hangs on a joint of the enemy cEm00 (kind OBJ_ID_EM66) and moves with it, until it falls off. */
#ifndef CEM66_H
#define CEM66_H

#include "types.h"
#include "cEmBase.h"
#include "emCloth.h"
#include "vec.h"

class cDamageTake;
class cEm00;

class cEm66 : public cEmBase {
public:
    /* its joints, the numbers for getParts: a tail, one joint behind the other. GUESS: the names */
    enum {
        PARTS_ROOT = 0,
        PARTS_TAIL_1 = 1,
        PARTS_TAIL_4 = 4
    };

    enum {
        PEN_NUM = 44
    };
    enum { /* m_Rno0 */
        R0_MOVE = 0,
        R0_DAMAGE = 1,
        R0_DIE = 2
    };
    /* GUESS: the names; the states R1_move_.. */
    enum eMove {
        MOVE_WAIT = 0,
        MOVE_FALL = 1
    };
    enum { /* m_Rno1 in R0_die */
        DIE_MOTION = 0,
        DIE_FADE = 1
    };

    cEm66();
    virtual ~cEm66();
    virtual int Initialize();
    virtual void Release();
    virtual void Move();
    void checkDamage();
    void R0_move();
    void R1_move_wait();
    void R1_move_fall();
    void R0_damage();
    void R0_die();
    void R1_die_motion();
    void R1_die_fade();
    virtual bool isClip() const;
    virtual void vfunc_20();
    int initModel();
    /* hangs it on the joint parts of pParent; pos and rot are measured from there */
    void setParent(cEm00 *pParent, int parts, const cVec &pos, const cVec &rot);
    void setFall(cEm00 *pEm); /* it comes off; pEm: from there, may be 0 */
    void calcParentPos(); /* place, angle and transparency from m_pParent */
    void setMotion(int no); /* the one that belongs to a motion of cEm00; 0 to 49 */
    void initCloth();
    void moveCloth();

    cDamageTake *m_pDamageTake; /* 0x670 */
    int m_DamageTakeColl[4];    /* 0x674 only the first is used. GUESS: four, as in cEma2 */
    GP_KAGE_WORK m_KageWork[GP_KAGE_WORK::FRAME_NUM]; /* 0x690 GUESS: nothing uses it */
    cVec field_0x1530;          /* 0x1530 */
    cVec field_0x1540;          /* 0x1540 */
    cVec field_0x1550;          /* 0x1550 */
    u32 m_Flag;                 /* 0x1560 not used here */
    f32 m_Gravity;              /* 0x1564 as in cEm30; nothing reads it */
    int m_FallSpeed;            /* 0x1568 */
    u8 field_0x156c[0x14];      /* 0x156C */
    cEm00 *m_pParent;           /* 0x1580 it hangs on this one */
    int m_ParentParts;          /* 0x1584 the number of the joint */
    cVec m_ParentPos;           /* 0x1590 its place on that joint */
    cVec m_ParentRot;           /* 0x15A0 */
    CLOTH_INFO m_Cloth;         /* 0x15B0 */
    PEN_INFO m_Pen[PEN_NUM];    /* 0x1630 */
    /* size 0x31B0 */
};

#endif
