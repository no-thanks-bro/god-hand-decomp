/* The number that rises where the player gets something, as the gold in r408. */
#ifndef CCOCKGETPOINT_H
#define CCOCKGETPOINT_H

#include "types.h"
#include "cCockBase.h"
#include "vec.h"

class cCockGetPoint : public cCockBase {
public:
    enum {
        POINT_NUM = 8, /* numbers at the same time */
        WORK_NUM = 11,
        COUNT_NONE = -1,
        COUNT_MAX = 36
    };

    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();
    void setData(cVec pos, u16 num, s16 otNo); /* does nothing in this version */

    cIDBase m_PointID[POINT_NUM]; /* 0x090 */
    cIDWork *m_pWork[WORK_NUM];   /* 0x310 */
    s8 m_Count[POINT_NUM];        /* 0x33C frames, COUNT_NONE: the place is free */
    /* size 0x350 */
};

#endif
