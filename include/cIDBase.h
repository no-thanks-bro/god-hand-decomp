/* A group of two-dimensional parts that are moved and drawn together. */
#ifndef CIDBASE_H
#define CIDBASE_H

#include "types.h"
#include "vec.h"

struct cIDWork;

class cIDBase {
public:
    cIDBase();
    cIDWork *getIDWork(int no);
    void move();
    void trans();
    void restartAnim();
    /* GUESS: the names of these three */
    void setWorldPos(cVec pos) { m_WorldPos = pos; }
    void setOffset(cVec offset) { m_Offset = offset; }
    void setOtNo(int no) { m_OtNo = no; }

    int field_0x00[8]; /* 0x00 */
    cVec m_WorldPos;   /* 0x20 GUESS: the place in the room where the group stands */
    cVec m_Offset;     /* 0x30 GUESS: from there, in the picture */
    f32 m_Scale;       /* 0x40 GUESS */
    s16 m_OtNo;        /* 0x44 GUESS: like cModel::field_0x2ac, which goes into it */
    u8 field_0x46[0xA]; /* 0x46 */
    /* size 0x50 */
};

#endif
