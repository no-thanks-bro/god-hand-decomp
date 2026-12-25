/* What the game remembers of a room. */
#ifndef CROOMSAVE_H
#define CROOMSAVE_H

#include "types.h"

struct EM_SAVE {
    s16 m_Pos[3];   /* 0x00 in 1/20 */
    s16 m_AngY;     /* 0x06 in degrees */
    int field_0x08; /* 0x08 */
    int field_0x0c; /* 0x0C */
    u8 field_0x10;  /* 0x10 */
    u8 field_0x11;  /* 0x11 */
    u8 field_0x12;  /* 0x12 */
    u8 m_No;        /* 0x13 */
    u8 m_Dead;      /* 0x14 */
};

struct OM_SAVE {
    u64 m_Name;   /* 0x0 the name of the object, 0: free */
    u8 m_Break;   /* 0x8 */
};

struct ROOM_SAVE {
    u32 field_0x00;    /* 0x0000 */
    u32 m_Flag;        /* 0x0004 each room has its own */
    u8 m_EmNum;        /* 0x0008 */
    EM_SAVE m_Em[64];  /* 0x000C */
    OM_SAVE m_Om[256]; /* 0x0610 */
    u32 m_Free[16];    /* 0x1610 each room has its own */
};

class cRoomSave {
public:
    void systemInit();
    int setEmDeadFlag(u32 no);
    int clearEmDeadFlag(u32 no);
    void setOmBreak(u64 name); /* the object is broken from now on */
    u32 &getFree(u32 no); /* 16 and more: m_Free of m_Local */

    ROOM_SAVE *m_pSave; /* 0x0000 that of this room */
    ROOM_SAVE m_Local;  /* 0x0008 for a room that is not remembered */
    int m_SaveNo;       /* 0x1658 0xFFFF: m_Local */
};

extern cRoomSave g_RoomSave;

#endif
