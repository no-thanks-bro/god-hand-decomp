/* The net of ways of a room: points, and lines between two of them. */
#ifndef PATHFINDING_H
#define PATHFINDING_H

#include "types.h"
#include "range.h"
#include "vec.h"

/* GUESS: the names of the two types, of their members and of those of PathFinding */
struct PATH_POINT {
    cVec m_Pos;     /* 0x00 */
    u16 *m_pLineNo; /* 0x10: the numbers of the lines that end here */
    u32 m_LineNum;  /* 0x14 */
    /* size 0x20 */
};

struct PATH_LINE {
    enum {
        ENABLE = 0x40000000, /* in m_Flag: the line can be used in any case */
        DISABLE = 0x80000000 /* in m_Flag */
    };

    u16 m_PointNo[2]; /* 0x0 */
    f32 m_Length;     /* 0x4 */
    u32 m_Flag;       /* 0x8 */
    /* size 0xC */
};

class PathFinding {
public:
    enum {
        NO_POINT = 0xFFFF /* in place of the number of a point */
    };

    PathFinding();
    void init();
    void setData(void *pData); /* 0: there is none. GUESS: the name */
    /* The numbers of the points from start to goal go to pPointNo, at most max; gives the length of the way.
       depth: how many points the way can have. */
    f32 search(int *pPointNo, u32 max, int start, int goal, int depth);

    PATH_LINE *getLine(int no) {
        if (!isInRange(no, 0, m_LineNum)) {
            return 0;
        }
        return &m_pLine[no];
    }
    PATH_POINT *getPoint(int no) {
        if (!isInRange(no, 0, m_PointNum)) {
            return 0;
        }
        return &m_pPoint[no];
    }

    u8 field_0x00;        /* 0x00 */
    PATH_LINE *m_pLine;   /* 0x04 */
    int m_LineNum;        /* 0x08 */
    PATH_POINT *m_pPoint; /* 0x0C */
    int m_PointNum;       /* 0x10 */
    u32 field_0x14;       /* 0x14 */
    u32 field_0x18;       /* 0x18 */
};

#endif
