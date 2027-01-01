/* A woman of the town (OBJ_ID_EMA5 to EMAB). She stands at her place, can be hurt and dies; m_Set.m_Kind chooses the kind. */
#ifndef CEMA5_H
#define CEMA5_H

#include "types.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cObjBase.h"
#include "vec.h"

class cDamageTake;
class cOmItem;
struct MESH;

class cEma5 : public cEmBase {
public:
    /* m_EmaFlag */
    enum {
        EMA_FAR_FADE = 1,         /* it fades out when it is far away */
        EMA_NO_WALL = 0x20,       /* no check of the walls in this frame */
        EMA_NO_THANK = 0x40,
        EMA_NO_GROUND = 0x10000   /* no check of the ground in this frame */
    };
    /* m_Set.m_Flag */
    enum {
        SET_FLAG_NO_THANK = 0x10000000 /* EMA_NO_THANK from the beginning */
    };
    /* m_Rno0 */
    enum {
        R0_MOVE = 0,
        R0_DAMAGE = 1,
        R0_DIE = 2
    };
    /* m_Rno1 in R0_die */
    enum {
        DIE_MOTION = 0,
        DIE_FADE = 1
    };

    cEma5();
    virtual ~cEma5();
    virtual int setup(const SET_EM_DATA *pSet, cEmBase *pParent);
    virtual void Release();
    virtual void Move();
    /* GUESS: the names of the functions that are not virtual */
    void checkDamage();
    void R0_move();
    void R1_move_wait();
    void R0_damage();
    void R1_damage_motion();
    void R0_die();
    void R1_die_motion();
    void R1_die_fade();
    virtual bool isClip() const;
    virtual void vfunc_20();
    int initModel();
    void moveHang(); /* a part that hangs loosely */

    cDamageTake *m_pDamageTake; /* 0x670 */
    int m_DamageTakeColl[4];    /* 0x674 */
    GP_KAGE_WORK m_KageWork[GP_KAGE_WORK::FRAME_NUM]; /* 0x690 */
    SET_EM_DATA m_Set;          /* 0x1530 */
    cVec field_0x1570;          /* 0x1570 */
    cVec field_0x1580;          /* 0x1580 */
    cVec m_StartPos;            /* 0x1590 */
    u32 m_EmaFlag;              /* 0x15A0 */
    f32 m_Gravity;              /* 0x15A4 */
    f32 m_FallSpeed;            /* 0x15A8 */
    f32 m_Timer;                /* 0x15AC 90 to 180 frames at the start, counted down; nothing reads it */
    cOmItem *m_pItem;           /* 0x15B0 */
    MESH *m_pHandR[4];          /* 0x15B4 */
    MESH *m_pHandL[4];          /* 0x15C4 */
    cVec m_HangPos;             /* 0x15E0 where the end of the loose part is */
    f32 m_HangSpeed;            /* 0x15F0 */
    u8 m_IsFadeOut;             /* 0x15F4 with EMA_FAR_FADE */
    /* size 0x1600 */
};

#endif
