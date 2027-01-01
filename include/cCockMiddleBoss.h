/* The bars with the vitality of the strong enemies of a stage, one for each of at most five. */
#ifndef CCOCKMIDDLEBOSS_H
#define CCOCKMIDDLEBOSS_H

#include "types.h"
#include "cCockBase.h"
#include "cDvd.h"
#include "cIDBase.h"
#include "vec.h"

class cObj;
class cEmBase;

class cCockMiddleBoss : public cCockBase {
public:
    enum {
        BAR_NUM = 5
    };
    enum eFlag {
        FLAG_SHOW = 0x80000000 /* the bars are on the screen, else above it */
    };
    /* bits of m_BarFlag */
    enum {
        BAR_FLAG_START = 0x40000000, /* the bar belongs to its enemy already */
        BAR_FLAG_END = 0x80000000    /* GUESS */
    };
    /* the parts of m_ID, the picture of the first one */
    enum {
        WORK_ROOT = 0,
        WORK_FACE = 1,
        WORK_NAME = 2 /* GUESS */
    };
    /* the parts of a bar */
    enum {
        BAR_WORK_ROOT = 0,
        BAR_WORK_RATE = 1,
        BAR_WORK_DAMAGE = 2, /* what was lost just now, behind the bar */
        BAR_WORK_NUM = 3
    };
    enum {
        DAMAGE_WAIT = 30, /* frames until BAR_WORK_DAMAGE follows the bar */
        CHANGE_WAIT = 10  /* another bar comes to the front at the soonest after so many */
    };

    /* a part of a texture, each value 0 to 1 */
    struct TEX_RECT {
        f32 v0; /* 0x0 */
        f32 u0; /* 0x4 */
        f32 v1; /* 0x8 */
        f32 u1; /* 0xC */
    };

    virtual void systemInit();
    virtual void roomInit(); /* loads its pictures */
    void roomExit();         /* GUESS: the name */
    void setObj(cObj *pObj); /* a bar for this one too, five at most */
    virtual void move();
    virtual void trans();
    /* GUESS: the names of both */
    void setFront(int no, int force); /* this bar is drawn as the first one, the others are weak */
    void removeDead();

    u32 m_Flag;                  /* 0x090 eFlag */
    f32 m_EndX;                  /* 0x094 the place of WORK_ROOT when it is there */
    f32 m_EndY;                  /* 0x098 */
    u8 field_0x9c[0x4];          /* 0x09C */
    void *m_pIDData;             /* 0x0A0 the file with its pictures */
    eDvdId m_DvdId;              /* 0x0A4 */
    int m_BarFlag[BAR_NUM];      /* 0x0A8 */
    cIDBase m_BarID[BAR_NUM];    /* 0x0C0 */
    cEmBase *m_pEm[BAR_NUM];     /* 0x250 */
    cVec m_Pos[BAR_NUM];         /* 0x270 */
    f32 m_Alpha[BAR_NUM];        /* 0x2C0 */
    f32 m_DamageRate[BAR_NUM];   /* 0x2D4 the length of BAR_WORK_DAMAGE */
    f32 m_Rate[BAR_NUM];         /* 0x2E8 the length of the bar */
    u16 m_DamageWait[BAR_NUM];   /* 0x2FC */
    TEX_RECT m_BarTex[BAR_NUM];  /* 0x308 the picture of the bar in the texture */
    u8 m_EmNum;                  /* 0x358 */
    cIDBase *m_pDispID[BAR_NUM]; /* 0x35C in the order in which they are drawn */
    u32 *m_pFaceTex[BAR_NUM];    /* 0x370 for WORK_FACE */
    s8 m_ChangeWait;             /* 0x384 */
    /* size 0x390 */
};

#endif
