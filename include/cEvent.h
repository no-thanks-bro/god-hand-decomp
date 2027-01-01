/* The scenes of the game (event/ev00.dat, ...). */
#ifndef CEVENT_H
#define CEVENT_H

#include "types.h"
#include "Sys.h"
#include "cDvd.h"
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

/* the file of a scene, event/evNN.dat; a table that it does not have has the offset 0 */
struct EVENT_DATA {
    enum eTable {
        TABLE_CAMERA = 0,
        TABLE_ACTOR_INFO = 1,
        TABLE_ACTOR_CUT = 2,
        TABLE_EFFECT = 5,
        TABLE_EFFECT_DATA = 6,
        TABLE_SCR_LIGHT = 7,
        TABLE_OBJ_LIGHT = 8,
        TABLE_FILTER = 9,
        TABLE_BGM = 10,
        TABLE_SE = 11,
        TABLE_WAIT = 16,
        TABLE_SCR_LAYER = 17,
        TABLE_FADE = 18,
        TABLE_VERTEX = 19,
        TABLE_VIB = 20,
        TABLE_ADDITIONAL_LIGHT = 21,
        TABLE_MAX = 22
    };

    void *getTable(eTable no) { return m_Offset[no] ? (u8 *)this + m_Offset[no] : 0; }

    u8 field_0x00;           /* 0x00 */
    u8 m_CutNum;             /* 0x01 */
    u8 m_ActorNum;           /* 0x02 */
    u32 m_Offset[TABLE_MAX]; /* 0x04 from the start of the file */
};

class cEvent {
public:
    /* m_Flag; GUESS: the names */
    enum eFlag {
        FLAG_PLAY = 1 << 0,
        FLAG_INIT_ENV = 1 << 1,   /* the number of the scene is set */
        FLAG_MOVE = 1 << 2,       /* its parts are started */
        FLAG_DEBUG_PLAY = 1 << 3, /* only its parts move */
        FLAG_CREATED = 1 << 4,    /* the figures are there */
        FLAG_WAIT_START = 1 << 5, /* it begins only when FLAG_START is set */
        FLAG_START = 1 << 6,
        FLAG_REL_LINKED = 1 << 7, /* the module Event.rel */
        FLAG_DATA = 1 << 8,       /* memory for the file of the scene is there */
        FLAG_MESS = 1 << 9,       /* m_MessNo counts */
        FLAG_NO_MEMORY = 1 << 28
    };
    enum eState {
        STATE_FADE_OUT = 0,
        STATE_RELEASE = 1, /* the enemies of the room go */
        STATE_LOAD = 2,
        STATE_PLAY = 3,
        STATE_QUIT = 4
    };
    /* m_Step of each state */
    enum { /* STATE_FADE_OUT */
        FADE_OUT_START,
        FADE_OUT_WAIT
    };
    enum { /* STATE_RELEASE; the steps between them only let a frame go by */
        RELEASE_EM = 0,
        RELEASE_CHECK_DATA = 6, /* the files of the enemies may stay */
        RELEASE_DATA = 8
    };
    enum { /* STATE_LOAD */
        LOAD_REL,
        LOAD_REL_WAIT,
        LOAD_DATA,
        LOAD_BGM_WAIT,
        LOAD_DATA_WAIT,
        LOAD_CREATE_WAIT,
        LOAD_START_WAIT /* until FLAG_START is set */
    };
    enum { /* STATE_PLAY */
        PLAY_INIT,
        PLAY_MAIN
    };
    enum { /* STATE_QUIT; the steps between them only let a frame go by */
        QUIT_START = 0,
        QUIT_END = 8
    };

    void systemInit();
    void release();
    void roomInit();
    void playStartWait(int no); /* the task that calls it sleeps until the scene is over */
    void playStart(int no);
    void move();
    int moveFadeOut();
    void startFadeOut();
    int isEndFadeOut();
    int moveRelease();
    int moveLoad();
    int movePlay();
    void movePlayInit();
    int movePlayMain(); /* 0: the scene is over */
    void movePlayQuit();
    void moveQuit();
    void quit();
    void startLoadRel();
    int isEndLoadRel();
    void linkRel();
    void unlinkRel();
    void startLoadData();
    int isEndLoadData();
    void initEnv(int no);
    void initWork();
    void clearSystem(int no);
    void setData(); /* gives the tables of the file to the parts */
    void startCreateWork();
    int isEndCreateWork() const;
    void startReleaseObj();
    int isEndReleaseObj();
    void releaseWork();
    /* functions of other files that the scene calls */
    void setExtraPlayMove(void (&func)(int, f32));
    void setExtraPlayMoveObj(void (&func)(cObj *, u8, int, f32));
    void setExtraPlayQuit(void (&func)(int));
    int getEventNo();
    f32 getCutFrame() const;
    u32 getCutNo();
    void setCutSyncMess(int cut); /* the cut waits for the message */
    void clearCutSync();
    int isPlaying() const;
    cObjBase *getObjPtr(eObjId id, u8 no);
    void setBgmInitFunc(void (*func)());
    void setMessNo(u16 no);
    bool isPlay() const { return flagCk(FLAG_PLAY); } /* from playStart() to the end. GUESS: the name */
    /* GUESS: the name */
    u16 getMessNo() const {
        if (flagCk(FLAG_MESS)) {
            return m_MessNo;
        }
        return 0xFFFF;
    }
    bool flagCk(eFlag flag) const { return (m_Flag & flag) != 0; }

    void setState(int state) {
        m_State = state;
        m_Step = 0;
        m_StepSub = 0;
        m_StateSub = 0;
    }

    void (*m_pBgmInitFunc)();  /* 0x00 called once in place of BgmEvDataInit() */
    s8 m_State;                /* 0x04 eState */
    s8 m_Step;                 /* 0x05 inside the state */
    u8 m_StepSub;              /* 0x06 */
    u8 m_StateSub;             /* 0x07 */
    int m_Flag;                /* 0x08 eFlag */
    eDvdId m_DvdId;            /* 0x0C */
    void *m_pRel;              /* 0x10 the module Event.rel */
    EVENT_DATA *m_pData;       /* 0x14 */
    int m_EventNo;             /* 0x18 */
    cVec m_PlPos;              /* 0x20 where the player was when it began */
    f32 m_PlAngY;              /* 0x30 */
    u8 m_Skipped;              /* 0x34 GUESS: 1: the player skipped it */
    EVENT_RESERVE *m_pReserve; /* 0x38 */
    u16 m_MessNo;              /* 0x3C the text of the scene */

    /* after the scene that was reserved: goes to the room or the point that belongs to it */
    void beginReserveJump() {
        m_pReserve->m_Flag &= ~(u32)(1 << EVENT_RESERVE::RESERVE_ON);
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
    void setReserveEvent(int no, u16 room, cVec pos, f32 angY) {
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
    void beginReserveEventJump(u16 room, u32 flag) {
        if (isSetReserveEventPosition()) {
            if (Sys.m_RoomNo != room) {
                if (isSetReserveEventSaveEnable()) {
                    Sce()->beginRoomJump(room, ZeroVec, 0.0f, 0, flag, 0);
                } else {
                    Sce()->beginRoomJump(room, ZeroVec, 0.0f, 0, flag, 1);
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
