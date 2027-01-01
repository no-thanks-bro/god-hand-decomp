/* The drawing lists of a frame: lists of packets that are drawn from the first entry to the last, and their chain. */
#ifndef COTMANAGER_H
#define COTMANAGER_H

#include "types.h"
#include "vec.h"

/* The ordering table that a packet goes into. The values have no names yet. */
enum eOtType {
    OT_TYPE_0 = 0,
    OT_TYPE_1 = 1,
    OT_TYPE_2 = 2, /* by the distance from the camera */
    OT_TYPE_3 = 3,
    OT_TYPE_4 = 4,
    OT_TYPE_6 = 6,
    OT_TYPE_7 = 7,
    OT_TYPE_8 = 8,
    OT_TYPE_9 = 9,
    OT_NUM = 10, /* in the order of the numbers, without the lists of type 10 */
    OT_MAX = 11
};

/* GUESS: the name. One list of packets, filled from its end: entry 0 is drawn last */
class cOt {
public:
    void alloc(u32 num);
    void clear();
    void add(u32 no, void *first, void *last);
    void link(cOt *pNext);

    u64 *m_pTag;                               /* 0x00 a tag of 16 bytes for each entry */
    u64 m_End[2] __attribute__((aligned(16))); /* 0x10 the tag behind the last entry: the end, or the next list */
    u32 m_Num;                                 /* 0x20 */
} __attribute__((aligned(128)));

/* GUESS: the name; two sets of all lists, one is filled while the other is drawn */
class cOtManager {
public:
    enum {
        FRAME_NUM = 2
    };

    void init();
    void setOt(int type, cOt *pOt);
    void clearOt(int type);
    void reset();
    void send();
    void add(eOtType type, u32 no, void *packet);
    void add(eOtType type, u32 no, void *first, void *last);
    u32 getNo(const cVec &pos);

    cOt m_Ot0[FRAME_NUM];     /* 0x000 */
    cOt m_Ot1[FRAME_NUM];     /* 0x100 */
    cOt m_Ot3[FRAME_NUM];     /* 0x200 */
    cOt m_Ot2[FRAME_NUM];     /* 0x300 by the distance from the camera */
    cOt m_Unused[FRAME_NUM];  /* 0x400 */
    cOt m_Ot4[FRAME_NUM];     /* 0x500 */
    cOt m_Ot5[FRAME_NUM];     /* 0x600 */
    cOt m_Ot6[FRAME_NUM];     /* 0x700 */
    cOt m_Ot7[FRAME_NUM];     /* 0x800 */
    cOt m_Ot8[FRAME_NUM];     /* 0x900 */
    cOt m_Ot9[FRAME_NUM];     /* 0xA00 */
    cOt *m_pOt[OT_MAX][FRAME_NUM]; /* 0xB00 */
    u8 m_Shift;               /* 0xB58 */
};

extern cOtManager OtManager; /* GUESS: the name */

#endif
