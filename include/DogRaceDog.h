/* A dog of the race in the casino. */
#ifndef DOGRACEDOG_H
#define DOGRACEDOG_H

#include "types.h"
#include "bit.h"
#include "cOm71.h"
#include "motion.h"
#include "vec.h"

/* GUESS: the names of the types and functions of this file; the game has none for them */
struct DOG_PARAM {
    int m_Name;         /* 0x00 number of the text */
    int m_Wait;         /* 0x04 frames until it starts */
    f32 m_StartSpeed;   /* 0x08 */
    f32 m_SpurtPos;     /* 0x0C so far before (or behind) the usual place it begins to run faster */
    f32 m_SpurtSpeed;   /* 0x10 */
    f32 m_FallPos;      /* 0x14 here it falls over, 0: it does not */
    u32 m_FallRate;     /* 0x18 per cent */
    f32 m_ConditionMin; /* 0x1C */
    f32 m_ConditionMax; /* 0x20 */
};

class DogRaceDog {
public:
    /* the names of the dogs: texts of the room, in English */
    enum {
        MESS_JAMBALICIOUS = 0x1001,
        MESS_AMATERASU,
        MESS_DIRTY_SANCHEZ,
        MESS_FANBOY,
        MESS_CHICHI_HUAHUA,
        MESS_MIKAMIS_HEAD,
        MESS_MASSIVE_DAMAGE,
        MESS_LEG_HUMPER,
        MESS_CHUCKS_BEARD,
        MESS_EL_PEDRO_LOCO,
        MESS_MACHO_SUAVE,
        MESS_FISSION_MAILED,
        MESS_FLEA_FAST,
        MESS_SEXY_MAID,
        MESS_GENERAL_LEE,
        MESS_37_IN_A_ROW,
        MESS_SALTY_DOG,
        MESS_MOJO,
        MESS_BOOM_HEADSHOT,
        MESS_LUCKY_CLOVER,
        MESS_BURRITO_LIBRE,
        MESS_VIEWTIFUL_PUP,
        MESS_49_CENT,
        MESS_MORE_COWBELL,
        MESS_WHIPS_CHAINS
    };

    /* m_Flag: numbers of the bits */
    enum {
        FLAG_GOAL = 0,
        FLAG_START = 1,
        FLAG_SPURT = 2,
        FLAG_NO_FALL = 3 /* it fell already, or it is in the goal */
    };

    DogRaceDog();
    bool initialize(u8 no, const DOG_PARAM &param);
    void release();

    int getName() { return m_Param.m_Name; }
    int getOdds() { return m_Odds; }
    void getParam(DOG_PARAM &param) { param = m_Param; }
    void getPos(cVec &pos) {
        if (m_pObj) {
            pos = *m_pObj->m_pPos;
        } else {
            pos = cVec(0.0f, 0.0f, 0.0f);
        }
    }
    void setPos(cVec pos) {
        if (m_pObj) {
            *m_pObj->m_pPos = pos;
        }
    }
    void setRot(cVec rot) {
        if (m_pObj) {
            m_pObj->m_Rot = rot;
        }
    }
    void setDisp(bool isDisp) {
        if (m_pObj) {
            if (isDisp) {
                m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            } else {
                m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
            }
        }
    }
    void show() { /* GUESS: the name */
        if (m_pObj) {
            u32 mask = ~cModel::MODEL_NO_CLIP_OUT;
            m_pObj->m_ModelFlag &= mask;
        }
    }
    void setSpeed(f32 speed) { SetMotionStep(m_pObj, speed); }
    void setMotionWait() {
        if (m_pObj) {
            m_pObj->SetMotionWait();
        }
    }
    void setMotionWin() {
        if (m_pObj) {
            m_pObj->SetMotion100();
        }
    }
    void setMotionLose() {
        if (m_pObj) {
            m_pObj->SetMotion102();
        }
    }
    void setStat2() { /* GUESS: bit 2, nothing asks for it */
        if (m_pObj) {
            bitOn(m_pObj->m_Stat, 2);
        }
    }
    /* true: the time is over */
    bool countWait() {
        if (m_Param.m_Wait) {
            m_Param.m_Wait--;
            return false;
        }
        return true;
    }

    cOm71 *m_pObj;     /* 0x00 */
    u8 m_No;           /* 0x04 */
    DOG_PARAM m_Param; /* 0x08 */
    int m_Odds;        /* 0x2C in tenths */
    u32 m_Flag;        /* 0x30 */
    int field_0x34;    /* 0x34 */
    int m_Ability;     /* 0x38 the better, the lower are its odds */
    f32 m_Condition;   /* 0x3C 1 is as usual */
    /* size 0x40 */
};

#endif
