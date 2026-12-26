/* Moves an object or one of its parts from one place to another in a given time: doors, shutters, things that sink. */
#ifndef COMSUB_H
#define COMSUB_H

#include "types.h"
#include "vec.h"

class cObj;
class cParts;

class cOmSub {
public:
    enum {
        FLAG_KEEP_ANG = 0x1,  /* setEndPos leaves the angles alone */
        FLAG_KEEP_POS = 0x2,  /* setEndPos leaves the position alone */
        FLAG_VIBRATION = 0x8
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
    int move(); /* 1: it still moves */
    /* parts: -1 the whole object; move: how far; begin, end: the parts of the time for getting faster and slower */
    void initMove1_pos(cObj *obj, int parts, u32 time, const cVec &move, f32 begin, f32 end);
    void initMove1_ang(cObj *obj, int parts, u32 time, const cVec &move, f32 begin, f32 end, u32 a);
    void initMove3_y(cObj *obj, int parts, const cVec &move, f32 a, f32 b, f32 c);
    void setEndPos();
    void setReverse(bool on); /* on: from the end to the place where it stands */
    void setVibration(u32 begin, u32 end, f32 a, f32 b, f32 c);

    u8 m_Step;           /* 0x000 */
    u8 m_Reverse;        /* 0x001 */
    u8 m_Type;           /* 0x002 which of the three ways to move */
    u8 m_Flag;           /* 0x003 FLAG_... */
    cObj *m_pObj;        /* 0x004 */
    cParts *m_pParts;    /* 0x008 what moves: a part or the object itself */
    cObj *m_pChild[8];   /* 0x00C they move along */
    f32 m_Count;         /* 0x02C */
    f32 m_Time0;         /* 0x030 */
    f32 m_Time1;         /* 0x034 */
    f32 m_Time2;         /* 0x038 */
    f32 m_Time3;         /* 0x03C */
    cVec *m_pPos;        /* 0x040 the position that is changed */
    u8 field_0x44[0xC];  /* 0x044 */
    cVec field_0x50;     /* 0x050 */
    cVec field_0x60;     /* 0x060 */
    cVec m_BasePos;      /* 0x070 where it stood */
    cVec m_BaseAng;      /* 0x080 */
    cVec m_MovePos;      /* 0x090 how far it goes */
    cVec m_MoveAng;      /* 0x0A0 */
    cVec m_EndPos;       /* 0x0B0 */
    cVec m_EndAng;       /* 0x0C0 */
    cVec m_StartPos;     /* 0x0D0 */
    cVec m_StartAng;     /* 0x0E0 */
    cVec field_0xf0;     /* 0x0F0 */
    cVec field_0x100;    /* 0x100 */
    cVec field_0x110;    /* 0x110 */
    cVec field_0x120;    /* 0x120 */
    f32 m_RateBegin;     /* 0x130 */
    f32 m_RateEnd;       /* 0x134 */
    f32 m_RateBeginOrg;  /* 0x138 as given; setReverse exchanges the two */
    f32 m_RateEndOrg;    /* 0x13C */
    f32 m_VibBegin;      /* 0x140 */
    f32 m_VibEnd;        /* 0x144 */
    f32 field_0x148;     /* 0x148 */
    f32 field_0x14c;     /* 0x14C */
    f32 field_0x150;     /* 0x150 */
    u8 field_0x154[0xC]; /* 0x154 */
    /* size 0x160: two of them lie side by side on the stack in r406 and r407 */
};

#endif
