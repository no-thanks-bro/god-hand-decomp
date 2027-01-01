/* An enemy that sleeps until a weapon lies near it; it takes the weapon away (kind OBJ_ID_EM30). */
#ifndef CEM30_H
#define CEM30_H

#include "types.h"
#include "cEmBase.h"
#include "vec.h"

class cDamageTake;

class cEm30 : public cEmBase {
public:
    enum { /* m_Rno0 */
        R0_MOVE = 0,
        R0_DAMAGE = 1,
        R0_DIE = 2
    };
    enum { /* m_Rno1 in R0_move */
        MOVE_WAIT = 0,
        MOVE_SLEEP = 1,
        MOVE_GO_WEAPON = 2,
        MOVE_TAKE_WEAPON = 3,
        MOVE_EVENT = 4
    };
    enum eFlag { /* in m_Flag, set anew in each frame */
        FLAG_NO_GROUND = 1 /* it does not fall and goes through walls */
    };

    cEm30();
    virtual ~cEm30();
    virtual int setup(const SET_EM_DATA *pSet, cEmBase *pParent);
    virtual void Release();
    virtual void Move();
    void R0_move();
    void R1_move_wait();
    void R1_move_sleep();
    void R1_move_goWeapon();
    void R1_move_takeWeapon();
    void R1_move_event();
    void R0_damage();
    void R0_die();
    virtual bool isClip() const;
    virtual void vfunc_20();
    int initModel();
    void setEvent(); /* it stands at a fixed place of the room for a second and goes away for good */

    cDamageTake *m_pDamageTake; /* 0x670 */
    int m_DamageTakeColl[4];    /* 0x674 only the first is used. GUESS: four, as in cEma2 */
    GP_KAGE_WORK m_KageWork[GP_KAGE_WORK::FRAME_NUM]; /* 0x690 GUESS: nothing uses it */
    cVec field_0x1530;          /* 0x1530 */
    cVec field_0x1540;          /* 0x1540 */
    cVec field_0x1550;          /* 0x1550 */
    u32 m_Flag;                 /* 0x1560 eFlag */
    f32 m_Gravity;              /* 0x1564 */
    f32 m_FallSpeed;            /* 0x1568 */
    /* size 0x1570 */
};

#endif
