/* The sub screen with the map of the stage; also where the player goes on after a room is lost. */
#ifndef CSUBSCRMAP_H
#define CSUBSCRMAP_H

#include "cSubScrBase.h"
#include "cRoomSave.h"

class cSubScrMap : public cSubScrBase {
public:
    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    cIDWork *m_pWork[28];    /* 0x080 */
    s8 field_0xf0;           /* 0x0F0 */
    u8 field_0xf1[0xF];      /* 0x0F1 */
    cVec field_0x100;        /* 0x100 */
    cVec field_0x110;        /* 0x110 */
    f32 field_0x120;         /* 0x120 */
    f32 field_0x124;         /* 0x124 */
    f32 field_0x128;         /* 0x128 */
    f32 field_0x12c;         /* 0x12C */
    s16 field_0x130;         /* 0x130 */
    u8 field_0x132;          /* 0x132 */
    u8 field_0x133;          /* 0x133 */
    u16 field_0x134;         /* 0x134 */
    u16 field_0x136;         /* 0x136 */
    cRoomJump m_RoomJump;    /* 0x138 */
    u8 field_0x13c[0x14];    /* 0x13C */
    /* size 0x150 */
};

#endif
