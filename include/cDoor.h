/* The way of the player from one room to another. */
#ifndef CDOOR_H
#define CDOOR_H

#include "types.h"
#include "vec.h"
#include "cRoomSave.h"

/* DOOR_JUMP::m_Flag */
enum {
    DOOR_FADE_WHITE = 0x1,
    DOOR_FADE_BLACK = 0x2,
    DOOR_NO_FADE_IN = 0x80000000 /* the next room does not come out of the colour by itself */
};

/* a place in a room to which the player goes
   GUESS: the name of the type */
struct DOOR_JUMP {
    enum { KIND_DIRECT = 1 }; /* m_Kind: without the question for the map of the casino */

    f32 m_Pos[3];   /* 0x00 */
    f32 m_AngY;     /* 0x0C */
    u16 m_RoomNo;   /* 0x10 */
    u8 m_DoorNo;    /* 0x12: the door of the next room at which the player comes out, 0xFF: none */
    u8 m_Kind;      /* 0x13: GUESS: the name; KIND_... */
    u32 m_Flag;     /* 0x14 DOOR_... */
};

class cDoor {
public:
    enum { ROOM_SAME = 0xFFFF }; /* m_Jump.m_RoomNo: another place in this room */

    void systemInit(); /* does nothing */
    void roomInit();
    void move();
    void setDoorJump(u8 no, u8 kind, u32 flag, u8 isNoMap); /* through the door no of the room */
    void setRoomJump(u16 room, const cVec &pos, f32 angY, u8 kind, u32 flag, u8 isNoMap);
    void setJump(u16 room, const cVec &pos, f32 angY, u8 kind, u32 flag, u8 isNoMap); /* loads the room also when it is this one */
    void setDoorJump(); /* begins the way to m_Jump */
    void jump();
    int getJumpData(u8 no, u8 kind, u8 flag, bool force, u8 isNoMap); /* 0: the room has no such door */
    void keyStop();
    void endJump();
    static u16 getRoomNo(u16 room); /* GUESS: the name; gives the same number */
    int isJumpOk(); /* first the player chooses on the map of the casino, if there is a choice */
    void setCasinoJumpPoint(u16 room, u8 no);
    void setCasinoJump(const DOOR_JUMP *pJump);
    const DOOR_JUMP *getJump() { return &m_Jump; } /* GUESS: the name */
    const DOOR_JUMP *getCasinoJump() { return &m_CasinoJump; } /* GUESS: the name */

    s16 m_Wait;             /* 0x00 GUESS: the name; frames after a way inside the room */
    DOOR_JUMP m_Jump;       /* 0x04 */
    DOOR_JUMP m_CasinoJump; /* 0x1C the way back out of the casino */
    cRoomJump m_RoomJump;   /* 0x34 */
    s8 m_Step;              /* 0x38 of jump() inside the room */
    s8 m_MapStep;           /* 0x39 of isJumpOk() */
    u8 m_IsNoMap;           /* 0x3A: it opens without the map */
};

extern cDoor Door;
extern cVec CasinoPos[2]; /* the places in the casino where the player can come in: cSubScrMap::m_CasinoPos */
extern f32 CasinoAng[2];

#endif
