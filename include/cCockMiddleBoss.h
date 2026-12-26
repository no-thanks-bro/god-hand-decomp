/* The bars with the vitality of the strong enemies of a stage, one for each of at most five. */
#ifndef CCOCKMIDDLEBOSS_H
#define CCOCKMIDDLEBOSS_H

#include "types.h"
#include "cCockBase.h"
#include "cIDBase.h"
#include "vec.h"

class cObj;

class cEmBase;

class cCockMiddleBoss : public cCockBase {
public:
    enum eFlag {
        FLAG_SHOW = 0x80000000 /* the bars are on the screen, else above it */
    };

    virtual void systemInit();
    virtual void roomInit(); /* loads its pictures */
    virtual void move();
    virtual void trans();
    void roomExit(); /* GUESS: the name */
    void setObj(cObj *pObj); /* a bar for this one too, five at most */

    u32 m_Flag;            /* 0x090 eFlag */
    f32 field_0x94;        /* 0x094 */
    f32 field_0x98;        /* 0x098 */
    u8 field_0x9c[0x4];    /* 0x09C */
    void *m_pIDData;       /* 0x0A0 the file with its pictures */
    int m_DvdId;           /* 0x0A4 */
    int field_0xa8[5];     /* 0x0A8 one of each for each enemy, as in the other groups of five */
    cIDBase m_BarID[5];    /* 0x0C0 */
    cEmBase *m_pEm[5];     /* 0x250 */
    cVec field_0x270[5];   /* 0x270 */
    f32 field_0x2c0[5];    /* 0x2C0 */
    f32 field_0x2d4[5];    /* 0x2D4 */
    f32 field_0x2e8[5];    /* 0x2E8 */
    s16 field_0x2fc[5];    /* 0x2FC */
    u8 field_0x306[0x52];  /* 0x306 */
    u8 m_EmNum;            /* 0x358 */
    cIDBase *m_pBarID[5];  /* 0x35C */
    int field_0x370[5];    /* 0x370 */
    u8 field_0x384;        /* 0x384 */
    /* size 0x390 */
};

#endif
