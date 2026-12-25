/* The scenes of the game (event/ev00.dat, ...). */
#ifndef CEVENT_H
#define CEVENT_H

#include "types.h"
#include "cObj.h"
#include "vec.h"

class cObjBase;

/* where the game goes on after a scene */
struct EVENT_RESERVE {
    int m_Flag;     /* 0x00 */
    int field_0x04; /* 0x04 */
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
};

extern cEvent Event;

#endif
