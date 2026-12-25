/* The way of the player from one room to another. */
#ifndef CDOOR_H
#define CDOOR_H

#include "types.h"
#include "vec.h"
#include "cRoomSave.h"

class cDoor {
public:
    void setJump(u16 room, const cVec &pos, f32 angY, u8 a, u32 b, u8 c);
    void setDoorJump();
    int getJumpData(u8 a, u8 b, u8 c, bool d, u8 e);
    void setCasinoJumpPoint(u16 room, u8 no);

    s16 field_0x00;       /* 0x00 */
    f32 m_Pos[3];         /* 0x04 */
    f32 m_AngY;           /* 0x10 */
    u16 m_RoomNo;         /* 0x14 */
    u8 field_0x16;        /* 0x16 */
    u8 field_0x17;        /* 0x17 */
    u32 field_0x18;       /* 0x18 */
    f32 m_CasinoPos[3];   /* 0x1C */
    f32 m_CasinoAngY;     /* 0x28 */
    u16 field_0x2c;       /* 0x2C */
    u8 field_0x2e;        /* 0x2E */
    u8 field_0x2f;        /* 0x2F */
    int field_0x30;       /* 0x30 */
    cRoomJump m_RoomJump; /* 0x34 */
    s8 field_0x38;        /* 0x38 */
    s8 field_0x39;        /* 0x39 */
    u8 field_0x3a;        /* 0x3A */
};

extern cDoor Door;

#endif
