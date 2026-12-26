/* The sounds that belong to places of a room: rivers, fires, machines. */
#ifndef CSESCR_H
#define CSESCR_H

#include "types.h"
#include "vec.h"

/* the file with them (TS). GUESS: the name */
struct SESCR_HEAD {
    char m_Name[4]; /* 0x0 */
    f32 m_Version;  /* 0x4 */
    int m_Ofs;      /* 0x8: of the first one */
    int m_Num;      /* 0xC: since version 1.1 */
};

/* one of them as it lies in the file; its points stand behind it */
class cSescr {
public:
    /* GUESS: the name */
    struct POINT {
        u8 field_0x0[0x10]; /* 0x0 */
    };

    void Move();
    int At_ck(cVec *a, f32 b, cVec *c);

    /* what comes behind it in the file */
    cSescr *GetNext() { return (cSescr *)((POINT *)this + m_PointNum) + 1; }

    cSescr *m_pNext;      /* 0x00: in the file: 1: there is one more behind it */
    u8 field_0x04[0xA];   /* 0x04 */
    u8 m_PointNum;        /* 0x0E */
    u8 field_0x0f[0x3];   /* 0x0F */
    u8 field_0x12;        /* 0x12 */
    u8 field_0x13;        /* 0x13 */
    int field_0x14;       /* 0x14 */
    u8 field_0x18[0x18];  /* 0x18 */
    /* 0x30: its points, m_PointNum of them */
};

#endif
