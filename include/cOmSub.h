/* Moves an object or one of its parts from one place to another in a given time: doors, shutters, things that sink. */
#ifndef COMSUB_H
#define COMSUB_H

#include "types.h"
#include "vec.h"
#include "mtx.h"
#include "cGameObj.h"
#include "objId.h"

/* GUESS: the names of these; the game only shows their code */
inline void vecAdd(const cVec &a, const cVec &b, cVec &dst) { dst = a + b; }
inline void vecSub(const cVec &a, const cVec &b, cVec &dst) { dst = a - b; }
inline void vecScale(const cVec &a, f32 rate, cVec &dst) { dst = a * rate; }

class cOmSub {
public:
    enum {
        FLAG_KEEP_ANG = 0x1,  /* setEndPos leaves the angles alone */
        FLAG_KEEP_POS = 0x2,  /* setEndPos leaves the position alone */
        FLAG_VIBRATION = 0x8,
        FLAG_GROUND = 0x10    /* move3: m_EndPos.y is the ground */
    };

    cOmSub() {
        m_Step = 0;
        m_Reverse = 0;
        m_Type = 0;
        m_pObj = 0;
        m_pParts = 0;
        m_Time0 = 0.0f;
        m_Time1 = 0.0f;
        m_Time2 = 0.0f;
        m_Time3 = 0.0f;
        m_RateBegin = 0.0f;
        m_RateEnd = 0.0f;
        m_RateBeginOrg = 0.0f;
        m_RateEndOrg = 0.0f;
        for (u32 i = 0; i < 8; i++) {
            m_pChild[i] = 0;
        }
    }

    /* GUESS: the name; obj moves along */
    void addChild(cObj *obj) {
        if (obj) {
            for (u32 i = 0; i < 8; i++) {
                if (m_pChild[i] == 0) {
                    m_pChild[i] = obj;
                    break;
                }
            }
        }
    }
    /* GUESS: the name */
    void removeChild(cObj *obj) {
        if (obj) {
            for (u32 i = 0; i < 8; i++) {
                if (m_pChild[i] == obj) {
                    m_pChild[i] = 0;
                    break;
                }
            }
        }
    }
    /* GUESS: the names of these */
    static cParts *getMovePart(cObj *obj, int parts) { return parts >= 0 ? obj->getParts(parts) : obj; }
    void setObj(cObj *obj, int parts) {
        if (obj) {
            cParts *pParts = getMovePart(obj, parts);
            if (pParts) {
                m_pObj = obj;
                m_pParts = pParts;
                if (parts >= 0) {
                    m_pPos = pParts->m_pLocalPos;
                } else {
                    m_pPos = pParts->m_pPos;
                }
                m_BasePos = *m_pPos;
                m_BaseAng = pParts->m_Rot;
            }
        }
    }
    static int isGameObj(cObj *obj) {
        int id = obj->m_Id;
        int result = 0;
        if (isIdInRange(id, OBJ_ID_PL, OBJ_ID_EM - 1) || isIdInRange(id, OBJ_ID_EM, OBJ_ID_OM) || isIdInRange(id, OBJ_ID_OM, OBJ_ID_EF) ||
            isIdInRange(id, OBJ_ID_EF, OBJ_ID_EL)) {
            result = 1;
        }
        return result;
    }
    void addPos(const cVec &move) {
        if ((m_Flag & FLAG_KEEP_POS) == 0) {
            if (m_pParts) {
                vecAdd(*m_pPos, move, *m_pPos);
                for (u32 i = 0; i < 8; i++) {
                    if (m_pChild[i]) {
                        vecAdd(*m_pChild[i]->m_pPos, move, *m_pChild[i]->m_pPos);
                        if (isGameObj(m_pChild[i]) == 1) {
                            ((cGameObj *)m_pChild[i])->setPos(*m_pChild[i]->m_pPos);
                        }
                    }
                }
            }
        }
    }
    void addAng(const cVec &move) {
        if ((m_Flag & FLAG_KEEP_ANG) == 0) {
            if (m_pParts) {
                cVec ang;
                cVec rot;
                rot = m_pParts->m_Rot;
                vecAdd(rot, move, ang);
                Adjust_theta_vec(ang);
                m_pParts->m_Rot = ang;
                m_pObj->calcParts();
                cVec trans;
                MtxGetTrans(trans, m_pParts->m_Mtx);
                for (u32 i = 0; i < 8; i++) {
                    cObj *pChild = m_pChild[i];
                    if (pChild) {
                        cVec ofs;
                        vecSub(*pChild->m_pPos, trans, ofs);
                        *pChild->m_pPos = m_pParts->m_Mtx * ofs;
                        if (isGameObj(m_pChild[i]) == 1) {
                            ((cGameObj *)m_pChild[i])->setPos(*m_pChild[i]->m_pPos);
                        }
                    }
                }
            }
        }
    }
    void movePosTo(const cVec &pos) {
        if (m_pParts) {
            cVec move;
            vecSub(pos, *m_pPos, move);
            addPos(move);
        }
    }
    void moveAngTo(const cVec &ang) {
        if (m_pParts) {
            cVec move;
            vecSub(ang, m_pParts->m_Rot, move);
            addAng(move);
        }
    }
    /* one of the three ways to move, and how far it has come. GUESS: the names */
    enum { TYPE_1, TYPE_2, TYPE_3 };
    enum {
        STEP_INIT,
        STEP_BEGIN, /* gets faster */
        STEP_EVEN_INIT,
        STEP_EVEN,
        STEP_BRAKE_INIT,
        STEP_BRAKE, /* gets slower */
        STEP_FINISH,
        STEP_END
    };
    enum { STEP3_INIT, STEP3_FALL, STEP3_FINISH, STEP3_END };

    int move(); /* 1: it still moves */
    /* GUESS: the names of the functions without another word; the game only shows their code */
    int move1(); /* faster, evenly, slower, in a given time */
    int move2(); /* does nothing */
    int move3(); /* it falls, and jumps up again until it is too slow */
    /* parts: -1 the whole object; move: how far; begin, end: the parts of the time for getting faster and slower */
    void initMove1_pos(cObj *obj, int parts, u32 time, const cVec &move, f32 begin, f32 end);
    void setMove1_pos(u32 time, const cVec &move, f32 begin, f32 end);
    void initMove1_ang(cObj *obj, int parts, u32 time, const cVec &move, f32 begin, f32 end, u32 flag);
    void setMove1_ang(u32 time, const cVec &move, f32 begin, f32 end, u32 flag);
    void setMove1(u32 time, const cVec &movePos, const cVec &moveAng, u32 flag, f32 begin, f32 end);
    void initMove3_y(cObj *obj, int parts, const cVec &speed, f32 accel, f32 height, f32 bounce);
    void setMove3_y(const cVec &speed, f32 accel, f32 height, f32 bounce);
    void getVibration(cVec &pos, cVec &ang); /* how far it shakes in this frame */
    void calcStartEnd();
    void setStartPos();
    void setEndPos();
    void setReverse(bool on); /* on: from the end to the place where it stands */
    void setVibration(u32 begin, u32 end, f32 rateBegin, f32 rate, f32 rateEnd);

    u8 m_Step;           /* 0x000 */
    u8 m_Reverse;        /* 0x001 */
    u8 m_Type;           /* 0x002 which of the three ways to move */
    u8 m_Flag;           /* 0x003 FLAG_... */
    cObj *m_pObj;        /* 0x004 */
    cParts *m_pParts;    /* 0x008 what moves: a part or the object itself */
    cObj *m_pChild[8];   /* 0x00C they move along */
    f32 m_Count;         /* 0x02C */
    f32 m_Time0;         /* 0x030 of the whole way */
    f32 m_Time1;         /* 0x034 getting faster */
    f32 m_Time2;         /* 0x038 evenly */
    f32 m_Time3;         /* 0x03C getting slower */
    cVec *m_pPos;        /* 0x040 the position that is changed */
    u8 field_0x44[0xC];  /* 0x044 */
    cVec m_SpeedPos;     /* 0x050 */
    cVec m_SpeedAng;     /* 0x060 */
    cVec m_BasePos;      /* 0x070 where it stood */
    cVec m_BaseAng;      /* 0x080 */
    cVec m_MovePos;      /* 0x090 how far it goes */
    cVec m_MoveAng;      /* 0x0A0 */
    cVec m_EndPos;       /* 0x0B0 */
    cVec m_EndAng;       /* 0x0C0 */
    cVec m_StartPos;     /* 0x0D0 */
    cVec m_StartAng;     /* 0x0E0 */
    cVec m_AccelPos;     /* 0x0F0 at the start */
    cVec m_BrakePos;     /* 0x100 at the end */
    cVec m_AccelAng;     /* 0x110 */
    cVec m_BrakeAng;     /* 0x120 */
    f32 m_RateBegin;     /* 0x130 */
    f32 m_RateEnd;       /* 0x134 */
    f32 m_RateBeginOrg;  /* 0x138 as given; setReverse exchanges the two */
    f32 m_RateEndOrg;    /* 0x13C */
    f32 m_VibBegin;      /* 0x140 */
    f32 m_VibEnd;        /* 0x144 */
    f32 m_VibRateBegin;  /* 0x148 how strongly it shakes in the first m_VibBegin frames */
    f32 m_VibRate;       /* 0x14C between them */
    f32 m_VibRateEnd;    /* 0x150 in the last m_VibEnd frames */
    f32 m_BounceRate;    /* 0x154 how much of its speed it keeps when it hits the ground */
    u8 field_0x158[0x8]; /* 0x158 */
    /* size 0x160: two of them lie side by side on the stack in r406 and r407 */
};

#endif
