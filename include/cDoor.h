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
    f32 m_Pos[3];   /* 0x00 */
    f32 m_AngY;     /* 0x0C */
    u16 m_RoomNo;   /* 0x10 */
    u8 field_0x12;  /* 0x12 goes to Sys.m_Unknown5BA */
    u8 field_0x13;  /* 0x13 goes to Sys.m_Unknown5B8; 1: no question for the map of the casino */
    u32 m_Flag;     /* 0x14 DOOR_... */
};

/* a door in the file of the room */
struct DOOR_DATA {
    s16 m_Pos[3];         /* 0x0 in 1/100 */
    s16 m_AngY;           /* 0x6 in degrees */
    s16 m_RoomNo;         /* 0x8 */
    u8 field_0x0a;        /* 0xA DOOR_JUMP::field_0x12 */
    u8 field_0x0b[0x9];   /* 0xB */
};

struct DOOR_DATA_HEAD {
    u32 m_Num;            /* 0x0 */
    DOOR_DATA m_Data[1];  /* 0x4 m_Num of them */
};

class cDoor {
public:
    enum { ROOM_SAME = 0xFFFF }; /* m_Jump.m_RoomNo: another place in this room */

    void systemInit(); /* does nothing */
    void roomInit();
    void move();
    void setDoorJump(u8 no, u8 a, u32 flag, u8 c); /* through the door no of the room */
    void setRoomJump(u16 room, const cVec &pos, f32 angY, u8 a, u32 flag, u8 c);
    void setJump(u16 room, const cVec &pos, f32 angY, u8 a, u32 flag, u8 c); /* loads the room also when it is this one */
    void setDoorJump(); /* begins the way to m_Jump */
    void jump();
    int getJumpData(u8 no, u8 a, u8 flag, bool force, u8 c); /* 0: the room has no such door */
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
