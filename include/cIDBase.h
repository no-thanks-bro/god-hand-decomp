/* A group of two-dimensional parts that are moved and drawn together. */
#ifndef CIDBASE_H
#define CIDBASE_H

#include "types.h"
#include "cIDManager.h"
#include "vec.h"

struct cIDWork;

class cIDBase {
public:
    cIDBase();
    int initialize(eIdData data, eIdNo no); /* 0: there is no such group */
    int setPackedMessData(eIdData data, eIdNo no); /* the messages of the file and their letters */
    int release();
    cIDWork *getIDWork(int no);
    void move();
    void trans();
    void restartAnim();
    void resetAnim();
    /* GUESS: the names of these three */
    void setWorldPos(cVec pos) { m_WorldPos = pos; }
    void setOffset(cVec offset) { m_Offset = offset; }
    void setOtNo(int no) { m_OtNo = no; }

    int field_0x00;    /* 0x00 */
    cIDWork *m_pWork;  /* 0x04 */
    u32 *m_pMess;      /* 0x08 GUESS: the file of setPackedMessData() */
    int m_WorkNum;     /* 0x0C */
    eIdNo m_No;        /* 0x10 */
    eIdData m_Data;    /* 0x14 */
    u8 field_0x18[2];  /* 0x18 */
    u16 field_0x1a;    /* 0x1A */
    u8 field_0x1c;     /* 0x1C */
    u8 field_0x1d;     /* 0x1D */
    u8 field_0x1e;     /* 0x1E */
    cVec m_WorldPos;   /* 0x20 GUESS: the place in the room where the group stands */
    cVec m_Offset;     /* 0x30 GUESS: from there, in the picture */
    f32 m_Scale;       /* 0x40 GUESS */
    s16 m_OtNo;        /* 0x44 GUESS: like cModel::field_0x2ac, which goes into it */
    u8 field_0x46[0xA]; /* 0x46 */
    /* size 0x50 */
};

#endif
