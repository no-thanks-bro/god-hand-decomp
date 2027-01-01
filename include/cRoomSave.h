/* What the game remembers of a room and the places where the player can appear in it. */
#ifndef CROOMSAVE_H
#define CROOMSAVE_H

#include "types.h"
#include "bit.h"
#include "fpu.h"
#include "vec.h"

/* a room in the table of cRoomJump */
struct ROOM_JUMP_ROOM {
    u16 room;   /* 0x0 */
    u8 posNum;  /* 0x2 */
    u8 posTop;  /* 0x3 the number of its first position */
};

/* a place where the player can appear */
struct ROOM_JUMP_POS {
    f32 x, y, z;         /* 0x00 */
    f32 angY;            /* 0x0C in degrees when it is not between -pi and pi */
    u8 field_0x10[0x20]; /* 0x10 */
};

/* the table; the positions stand behind the rooms */
struct ROOM_JUMP_TBL {
    u32 roomNum;            /* 0x0 */
    u32 field_0x04;         /* 0x4 */
    u32 posOffset;          /* 0x08 from here to the positions */
    u32 field_0x0c;         /* 0x0C */
    ROOM_JUMP_ROOM room[1]; /* 0x10 roomNum of them */
};

class cRoomJump {
public:
    cRoomJump();
    cRoomJump(u32 *tbl);
    void setTblAddr(u32 *tbl);
    void setNextPos(u16 room, u8 no, cVec *pos); /* pos: gets the position, the angle in w; may be 0 */
    ROOM_JUMP_ROOM *getRoom(u16 room);           /* 0: not in the table */
    ROOM_JUMP_POS *getPos(u16 room, u8 no);      /* 0: there is none */

    u32 *m_pTbl; /* 0x0 a ROOM_JUMP_TBL */
};

/* an enemy as the file of the room places it */
struct EM_SET {
    cVec pos;            /* 0x00 */
    cVec ang;            /* 0x10 */
    int flag;            /* 0x20 */
    int kindFlag;        /* 0x24 SET_EM_DATA::m_KindFlag */
    u8 appPattern;       /* 0x28 */
    u8 kind;             /* 0x29 without OBJ_ID_EM, like the next one */
    u8 idLow;            /* 0x2A */
    u8 no;               /* 0x2B */
    u8 field_0x2c[0x14]; /* 0x2C */
};

#define EM_POS_SCALE 20.0f /* in EM_SAVE */
#define EM_POS_UNIT 0.05f  /* and back */

struct EM_SAVE {
    bool isAlive() { return m_Dead != 1; }
    cVec getPos() {
        cVec pos(itof(m_Pos[0]) * EM_POS_UNIT, itof(m_Pos[1]) * EM_POS_UNIT, itof(m_Pos[2]) * EM_POS_UNIT);
        return pos;
    }

    /* m_KindFlag, that of SET_EM_DATA */
    enum {
        KIND_FLAG_OTHER = 1 /* the second look of its kind: OBJ_ID_EM27 for OBJ_ID_EM00 and so on */
    };

    s16 m_Pos[3];    /* 0x00 in 1/20 */
    s16 m_AngY;      /* 0x06 in degrees */
    u32 m_Flag;      /* 0x08 */
    int m_KindFlag;  /* 0x0C SET_EM_DATA::m_KindFlag */
    u8 m_AppPattern; /* 0x10 */
    u8 m_Kind;       /* 0x11 cGameObj::m_EmKind without OBJ_ID_EM */
    u8 m_IdLow;      /* 0x12 the eObjId without OBJ_ID_EM */
    u8 m_No;         /* 0x13 */
    u8 m_Dead;       /* 0x14 */
    s16 m_Hp;        /* 0x16 */
};

struct OM_SAVE {
    u64 m_Name;   /* 0x0 the name of the object, 0: free */
    u8 m_Break;   /* 0x8 */
};

struct ROOM_SAVE {
    enum {
        EM_NUM = 64,
        OM_NUM = 256,
        FREE_NUM = 16
    };
    /* m_State */
    enum {
        STATE_EM_SET = 0x80000000 /* the enemies of the file are in m_Em */
    };

    u32 m_State;       /* 0x0000 STATE_... */
    u32 m_Flag;        /* 0x0004 each room has its own */
    u8 m_EmNum;        /* 0x0008 */
    EM_SAVE m_Em[EM_NUM];         /* 0x000C */
    OM_SAVE m_Om[OM_NUM];         /* 0x0610 */
    int m_Free[FREE_NUM];         /* 0x1610 each room has its own */
};

/* the rooms of a stage that are remembered. GUESS: the name */
struct ROOM_SAVE_WORK {
    ROOM_SAVE m_Room[7];
};

class cRoomSave {
public:
    void systemInit();
    void setRoom(u16 room);
    void setOmBreak(u64 name); /* the object is broken from now on */
    bool isOmBreak(u64 name);
    bool isOmBreak(u16 room, u64 name); /* only for a room of the same stage */
    void setEmNum(u32 num);
    u32 getEmNum();
    void initEm(u32 num, const EM_SET *pSet);
    EM_SAVE *getEm(u32 index);
    EM_SAVE *searchEm(u32 no); /* 0: none has this number, or it is 0xFF */
    int setEmDeadFlag(u32 no);
    int clearEmDeadFlag(u32 no);
    int &getFree(u32 no); /* 16 and more: m_Free of m_Local */

    /* GUESS: the names; the flags of the room, counted from the highest one */
    bool ckFlag(int no) {
        if (no < 32) {
            return bitCkTop(&m_pSave->m_Flag, no);
        }
        return false;
    }
    void onFlag(int no) {
        if (no < 32) {
            bitOnTop(&m_pSave->m_Flag, no);
        }
    }
    void offFlag(int no) {
        if (no < 32) {
            bitOffTop(&m_pSave->m_Flag, no);
        }
    }

    ROOM_SAVE *m_pSave; /* 0x0000 that of this room */
    ROOM_SAVE m_Local;  /* 0x0008 for a room that is not remembered */
    int m_SaveNo;       /* 0x1658 0xFFFF: m_Local */
};

extern cRoomSave g_RoomSave;
inline cRoomSave &RoomSave() { return g_RoomSave; } /* GUESS: the name */
extern ROOM_SAVE_WORK RoomSaveWork;

#endif
