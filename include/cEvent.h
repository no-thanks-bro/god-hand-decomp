/* The scenes of the game (event/ev00.dat, ...). */
#ifndef CEVENT_H
#define CEVENT_H

#include "types.h"
#include "Sys.h"
#include "cObj.h"
#include "cScenario.h"
#include "objId.h"
#include "string.h"
#include "vec.h"

class cObjBase;

/* where the game goes on after a scene */
struct EVENT_RESERVE {
    enum eFlag { /* the numbers of the bits */
        RESERVE_ON = 0,
        RESERVE_POSITION = 1, /* m_RoomNo, m_Pos and m_AngY count, not m_PointNo */
        RESERVE_SAVE_ENABLE = 3,
        RESERVE_SAVE_ENABLE2 = 4
    };

    int m_Flag;     /* 0x00 eFlag */
    int m_EventNo;  /* 0x04 */
    u16 m_RoomNo;   /* 0x08 */
    u16 m_PointNo;  /* 0x0A */
    cVec m_Pos;     /* 0x10 */
    f32 m_AngY;     /* 0x20 */
};

class cEvent {
public:
    enum eFlag {
        EVENT_PLAY = 1
    };

    void playStartWait(int no); /* the task that calls it sleeps until the scene is over */
    void playStart(int no);
    void movePlayInit();
    void movePlayQuit();
    void initEnv(int no);
    void clearSystem(int a);
    void startCreateWork();
    int isEndCreateWork() const;
    void startReleaseObj();
    void releaseWork();
    f32 getCutFrame() const;
    int isPlaying() const;
    cObjBase *getObjPtr(eObjId id, u8 no);
    bool flagCk(eFlag flag) const { return (m_Flag & flag) != 0; }

    int field_0x00;            /* 0x00 */
    s8 m_State;                /* 0x04 3: it plays */
    s8 field_0x05;             /* 0x05 */
    u8 field_0x06;             /* 0x06 */
    u8 field_0x07;             /* 0x07 */
    u32 m_Flag;                /* 0x08 eFlag */
    int field_0x0c;            /* 0x0C */
    void *field_0x10;          /* 0x10 */
    void *field_0x14;          /* 0x14 */
    int field_0x18;            /* 0x18 */
    cVec m_PlPos;              /* 0x20 where the player was when it began */
    f32 m_PlAngY;              /* 0x30 */
    u8 field_0x34;             /* 0x34 */
    EVENT_RESERVE *m_pReserve; /* 0x38 */
    u16 field_0x3c;            /* 0x3C */

    /* after the scene that was reserved: goes to the room or the point that belongs to it */
    void beginReserveJump() {
        m_pReserve->m_Flag &= 0xFFFFFFFE;
        if (isSetReserveEventPosition()) {
            if (Sys.m_RoomNo != m_pReserve->m_RoomNo) {
                if (isSetReserveEventSaveEnable2()) {
                    Sce()->beginRoomJump(getReserveRoomNo(), getReserveJumpPosition(), getReserveJumpAngY(), 0, 0, 0);
                } else {
                    Sce()->beginRoomJump(getReserveRoomNo(), getReserveJumpPosition(), getReserveJumpAngY(), 0, 0, 1);
                }
            }
        } else if (isSetReserveEventSaveEnable2()) {
            Sce()->beginRoomJump(getReserveJmpPointNo(), 0, 2, 0);
        } else {
            Sce()->beginRoomJump(getReserveJmpPointNo(), 0, 2, 1);
        }
    }
    /* a scene in another room. GUESS: the names of the next four */
    void setReserveEvent(int no, u16 room, const cVec &pos, f32 angY) {
        clearReserveEventWork();
        m_pReserve->m_EventNo = no;
        m_pReserve->m_RoomNo = room;
        m_pReserve->m_Pos = pos;
        m_pReserve->m_AngY = angY;
        m_pReserve->m_Flag |= (1 << EVENT_RESERVE::RESERVE_ON) | (1 << EVENT_RESERVE::RESERVE_POSITION);
    }
    void setReserveEventSaveEnable() { m_pReserve->m_Flag |= 1 << EVENT_RESERVE::RESERVE_SAVE_ENABLE; }
    void setReserveEventSaveEnable2() { m_pReserve->m_Flag |= 1 << EVENT_RESERVE::RESERVE_SAVE_ENABLE2; }
    /* goes to the room where the scene is played */
    void beginReserveEventJump(u16 room, u32 a) {
        if (isSetReserveEventPosition()) {
            if (Sys.m_RoomNo != room) {
                if (isSetReserveEventSaveEnable()) {
                    Sce()->beginRoomJump(room, ZeroVec, 0.0f, 0, a, 0);
                } else {
                    Sce()->beginRoomJump(room, ZeroVec, 0.0f, 0, a, 1);
                }
            }
        }
    }
    void clearReserveEventWork() { memset(m_pReserve, 0, sizeof(EVENT_RESERVE)); }
    f32 getReserveJumpAngY() { return m_pReserve->m_AngY; }
    cVec getReserveJumpPosition() { return m_pReserve->m_Pos; }
    u16 getReserveJmpPointNo() { return m_pReserve->m_PointNo; }
    u16 getReserveRoomNo() { return m_pReserve->m_RoomNo; }
    int isSetReserveEventSaveEnable2() { return (m_pReserve->m_Flag >> EVENT_RESERVE::RESERVE_SAVE_ENABLE2) & 1; }
    int isSetReserveEventSaveEnable() { return (m_pReserve->m_Flag >> EVENT_RESERVE::RESERVE_SAVE_ENABLE) & 1; }
    int isSetReserveEventPosition() { return (m_pReserve->m_Flag >> EVENT_RESERVE::RESERVE_POSITION) & 1; }
    bool isSetReserveEvent() { return ((m_pReserve->m_Flag >> EVENT_RESERVE::RESERVE_ON) & 1) != 0; }
};

extern cEvent Event;

#endif
