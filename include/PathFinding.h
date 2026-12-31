/* The net of ways of a room: points, and lines between two of them. */
#ifndef PATHFINDING_H
#define PATHFINDING_H

#include "types.h"
#include "bit.h"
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
        /* bits of m_Flag, counted from the highest one: bitCkTop() */
        DISABLE = 0,
        ENABLE = 1, /* the line can be used in any case */
        ONE_WAY = 2 /* only from the first point to the second */
    };

    /* the point at the other end */
    int getOther(int no) const {
        if (m_PointNo[0] == no) {
            return m_PointNo[1];
        }
        if (m_PointNo[1] == no) {
            return m_PointNo[0];
        }
        return -1;
    }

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

    /* the numbers and places of the three lists in the data */
    struct HEAD {
        int pointNum;  /* 0x00 */
        int ofsPoint;  /* 0x04 */
        int lineNum;   /* 0x08 */
        int ofsLine;   /* 0x0C */
        int lineNoNum; /* 0x10 */
        int ofsLineNo; /* 0x14 */
    };

    PathFinding();
    void init();
    void setData(void *pData); /* 0: there is none. GUESS: the name */
    void setData(HEAD *pHead, u8 *pData);
    /* The numbers of the points from start to goal go to pPointNo, at most max; gives the length of the way.
       depth: how many points the way can have. */
    f32 search(int *pPointNo, u32 max, int start, int goal, int depth);

    int getNearPoint(const cVec &pos);
    int getNearPointXZ(const cVec &pos);

    PATH_LINE *getLine(int no) {
        if (isInRange(no, 0, m_LineNum) == false) {
            return 0;
        }
        return &m_pLine[no];
    }
    PATH_POINT *getPoint(int no) {
        if (isInRange(no, 0, m_PointNum) == false) {
            return 0;
        }
        return &m_pPoint[no];
    }

    u8 m_IsCopy;          /* 0x00: GUESS: 1: setData copies the lists into memory of its own, else they stay in the data */
    PATH_LINE *m_pLine;   /* 0x04 */
    int m_LineNum;        /* 0x08 */
    PATH_POINT *m_pPoint; /* 0x0C */
    int m_PointNum;       /* 0x10 */
    u16 *m_pLineNo;       /* 0x14: the lines of all points */
    int m_LineNoNum;      /* 0x18 */
};

#endif
