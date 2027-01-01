/* The sounds and the music. */
#ifndef CSND_H
#define CSND_H

#include "types.h"
#include "cObj.h"
#include "libvu0.h"
#include "cSceAtManager.h"

class cParts;

/* a block of sounds */
enum {
    SE_BLK_NUM = 52 /* GUESS */
};
enum eSeBlk {
    SE_BLK_CORE, /* always there */
    SE_BLK_EM,   /* that of the enemy who makes the sound */
    SE_BLK_ROOM  /* changes with the room */
};

/* sounds of SE_BLK_CORE. GUESS: the names, by where they are called */
enum {
    SE_NO_BREAK_GUARD = 1,      /* the guard of an enemy breaks; also a blow in a moment when it is weak */
    SE_NO_BOMB = 2,
    SE_NO_APPEAR = 5,           /* of a devil and the like */
    SE_NO_HIT = 10,             /* a blow, also on something that it does not break */
    SE_NO_TAKE_WEAPON = 41,     /* the player takes one up */
    SE_NO_DODGE = 42,
    SE_NO_BLOW_AWAY_1 = 43,     /* an enemy flies away; both at once */
    SE_NO_BLOW_AWAY_2 = 46,
    SE_NO_WIN = 0x35,  /* GUESS: the names of these two; also when the level of the game goes up */
    SE_NO_LOSE = 0x38, /* also when it goes down */
    SE_NO_CRASH = 0x5B, /* GUESS: something heavy hits the ground or a wall */
    SE_NO_HIT_LIGHT = 100,      /* a quick blow of the player */
    SE_NO_HIT_RUN = 119,        /* the player runs into an enemy */
    SE_NO_DIZZY = 140,
    SE_NO_PL_DAMAGE_LIGHT = 206, /* SE_NO_PL_...: the voice of the player */
    SE_NO_PL_DAMAGE_1 = 207,
    SE_NO_PL_DAMAGE_2 = 208,
    SE_NO_PL_DIE = 214,
    SE_NO_PL_DAMAGE_DOWN = 215, /* thrown to the ground, still alive */
    SE_NO_HIT_EM = 240,         /* a blow of an enemy; also of weapons and objects */
    SE_NO_HIT_EM_STRONG = 245,  /* a heavy one */
    SE_NO_HIT_EM_2 = 246,       /* a blow of an enemy or one that its guard stops */
    SE_NO_ANGER = 247,          /* an enemy gets angry */
    SE_NO_ITEM = 250,           /* an item appears */
    SE_NO_SHOT = 0x104, /* of a cannon */
    SE_NO_CHARGE = 283,         /* as long as the player gathers strength for a blow */
    SE_NO_HIT_STRONG = 289,     /* beside the sound of a blow while the player has more strength */
    SE_NO_HIT_HEAVY = 291,      /* a heavy blow */
    SE_NO_SHOCK = 299,          /* beside the sound of a blow: DAMAGE_NO_..._SHOCK, DAMAGE_NO_BOMB3 */
    SE_NO_HIT_OM63 = 311,       /* a weapon of the kind OM63 or OMB7 hits */
    SE_NO_DECIDE = 0x15E,
    SE_NO_CURSOR = 0x15F,
    SE_NO_BEEP = 0x160, /* that cannot be chosen */
    SE_NO_CANCEL = 0x161,
    SE_NO_PHOTO = 0x164, /* GUESS: the picture of a page changes */
    SE_NO_COUNT = 0x165  /* a number goes up */
};

/* sounds of SE_BLK_ROOM that are the same in several rooms; 50 to 60 are those of the scenes, different in each. GUESS: the names */
enum {
    SE_ROOM_OBJ_BREAK = 0,    /* most of the small things that break, and doors */
    SE_ROOM_DOOR = 3,         /* a door opens or closes */
    SE_ROOM_BOARD_BREAK = 4,  /* a board or one of its posts */
    SE_ROOM_GLASS = 10,
    SE_ROOM_BREAK = 12,      /* a door or a roof breaks */
    SE_ROOM_GATE_TURN = 13,  /* two wings turn open */
    SE_ROOM_GATE_SLIDE = 14, /* or go apart */
    SE_ROOM_OBJ_BREAK_2 = 15, /* small things of another kind */
    SE_ROOM_UNLOCK = 20,     /* with the keys */
    SE_ROOM_BRIDGE_TURN = 31, /* a bridge or a flap */
    SE_ROOM_BRIDGE_END = 32,
    SE_ROOM_CARD = 40,       /* one of the three cards at the sealed door */
    SE_ROOM_CARD_LAST = 41,
    SE_ROOM_SPLASH = 80,      /* something falls into water */
    SE_ROOM_CLOSE = 0x82, /* a door or a fence */
    SE_ROOM_CLOSE_END = 0x83,
    SE_ROOM_OPEN = 0x84,
    SE_ROOM_TRAP_BREAK = 135, /* a press, an arm, a post that shoots */
    SE_ROOM_TRAP_HIT = 140,
    SE_ROOM_COUNT_DOWN = 0xB0, /* 3, 2, 1 */
    SE_ROOM_COUNT_START = 0xB1,
    SE_ROOM_LAST_EM_CALL = 0xBE, /* all are dead, one more will come */
    SE_ROOM_LAST_EM_1 = 0xC0,    /* there he is; both at once */
    SE_ROOM_LAST_EM_2 = 0xC1,
    SE_ROOM_SHOCK_1 = 0xD2, /* of the electric floor and fence; both at once */
    SE_ROOM_SHOCK_2 = 0xD3,
    SE_ROOM_GROUP = 0x104 /* the next group of enemies comes */
};

/* GUESS: a value only gives the type its size */
enum eSndId {
    SND_ID_0
};

/* the names are not known yet; a room sets 1 when a battle begins */
enum eBgmState {
    BGM_STATE_0,
    BGM_STATE_1,
    BGM_STATE_2,
    BGM_STATE_3,
    BGM_STATE_4,
    BGM_STATE_NUM
};

/* who plays the music. GUESS: the names; a value only gives the type its size */
enum eBgmPt {
    BGM_PT_0,
    BGM_PT_1
};

/* a piece of music that a scene or a room asks for; the names are not known yet */
enum eBgmReqNo {
    BGM_REQ_ROOM = -2, /* GUESS: the name; in the jukebox: the music of the room goes on */
    BGM_REQ_NONE = -1, /* GUESS */
    BGM_REQ_0,
    /* the casino. GUESS: the names */
    BGM_REQ_DOG_RACE = 35,
    BGM_REQ_DOG_RACE_LOSE = 36,
    BGM_REQ_DOG_RACE_WIN = 37,
    BGM_REQ_CARD_LOSE = 40,
    BGM_REQ_CARD_WIN = 41,
    BGM_REQ_SLOT = 49,
    BGM_REQ_SLOT_WIN = 50, /* of 777 and the treasure */
    BGM_REQ_SLOT_BAR = 51
};

class cBgm;
class cBgmData;
class cSeData;
class cSe;
class cSescr;

/* GUESS: the names */
struct SE_AREA : public cSceHitArea {
    int m_In;            /* 0x2C what counts inside of it */
    int field_0x30;      /* 0x30 */
    int m_Off;           /* 0x34 not looked at */
};

/* what a room says about its sounds (SEH). GUESS: the name */
struct SE_HEAD {
    char m_Name[4];     /* 0x00 */
    f32 m_Version;      /* 0x04 */
    u8 m_AreaNum;       /* 0x08 */
    s8 m_AreaOut;       /* 0x09 what counts outside of all areas */
    int m_MemSize;      /* 0x0C */
    int m_EfxNo;        /* 0x10 cSnd::SetEfx */
    u8 field_0x14[0xC]; /* 0x14 */
    SE_AREA m_Area[1];  /* 0x20 m_AreaNum of them, the last one counts first */
};

/* an area of a room that changes the music. GUESS: the names of the members */
struct BGM_HIT : public cSceHitArea {
    enum {
        /* m_Kind */
        KIND_ATTR,      /* m_No0: a bit of cSnd::m_BgmAttr, m_No1: ATTR_... */
        KIND_VOL,       /* m_Vol, m_VolAdd */
        KIND_LEVEL,
        KIND_START,     /* begins a piece */
        KIND_DEF_ATTR,  /* as KIND_ATTR, for m_BgmDefAttr */
        KIND_HIT,       /* switches the areas with the number m_No0 on or off */
        KIND_DISTANCE,  /* a piece that gets louder near a place */
        KIND_SUSPEND,   /* sets or clears a bit of m_SuspendFlag */
        /* m_No1 */
        ATTR_SET = 0,
        ATTR_ADD,
        ATTR_CLEAR,
        /* m_State: the player */
        STATE_IN = 0x1,
        STATE_ENTER = 0x2,
        STATE_LEAVE = 0x4,
        /* m_Shape */
        SHAPE_AREA = 0, /* the middle of the area */
        SHAPE_POINT,
        SHAPE_LINE,
        /* m_Ear */
        EAR_CAMERA = 0,
        EAR_PLAYER
    };

    bool isIn() { return m_State & STATE_IN; }
    bool isInOrEnter() { return m_State & (STATE_IN | STATE_ENTER); }
    bool isOut() { return !(m_State & STATE_IN); }

    union {
        int m_Blk;       /* 0x2C */
        f32 m_Vol;
    };
    union {
        int m_BgmNo;     /* 0x30 */
        f32 m_VolAdd;
        bool m_On;
    };
    union {
        int m_Level;     /* 0x34 */
        f32 m_FadeTime;
    };
    union {
        f32 m_LevelTime; /* 0x38 */
        f32 m_AddVol;
    };
    u8 m_IsAlone;        /* 0x3C the other pieces are silent meanwhile */
    u8 m_Group;          /* 0x3D the piece goes on while the player is in another area of the group */
    u8 m_Ear;            /* 0x3E */
    u8 m_Shape;          /* 0x3F */
    f32 m_Pos0[3];       /* 0x40 */
    f32 m_Pos1[3];       /* 0x4C */
    u8 field_0x58[4];    /* 0x58 */
    int m_State;         /* 0x5C */
    u8 field_0x60[8];    /* 0x60 */
    u32 m_Kind;          /* 0x68 */
};

/* what a room says about its music (BMH). GUESS: the names of the members */
struct BGM_HEAD {
    char m_Name[4];         /* 0x00 */
    f32 m_Version;          /* 0x04 */
    u16 m_HitNum;           /* 0x08 */
    f32 m_VolAdd;           /* 0x0C cSnd::m_DefVolAdd */
    BGM_HIT m_Hit[1];       /* 0x10 m_HitNum of them */
};

/* GUESS: the names of both */
struct BGM_LEVEL {
    int field_0x0; /* 0x0 */
    int m_Level;   /* 0x4 */
};

/* the volumes of the tracks on each level */
struct BGM_TRACK {
    int m_TrkNum;  /* 0x0 */
    int field_0x4; /* 0x4 */
    int m_Top;     /* 0x8 GetBgmTrackVol, for level 0 */
    f32 m_Time;    /* 0xC frames of the change to another level */
};

/* for a room, one line for each of its numbers. GUESS: the names of these three */
struct BGM_ROOM_ATTR {
    u16 m_RoomNo;       /* 0x0 */
    s16 m_Attr;         /* 0x2 */
    u8 field_0x4[0x8];  /* 0x4 */
};

struct BGM_ROOM_ATTR_LIST {
    int m_Top;
    int m_Num;
};

struct BGM_TBL {
    BGM_ROOM_ATTR_LIST *m_pList;   /* 0x00 */
    int field_0x04;                /* 0x04 */
    BGM_ROOM_ATTR *m_pRoomAttr;    /* 0x08 */
    int field_0x0c;                /* 0x0C */
    BGM_LEVEL *m_pLevel;           /* 0x10 */
    BGM_TRACK *m_pTrack;           /* 0x14 */
    int field_0x18;                /* 0x18 */
    s16 *m_pTrackVol;              /* 0x1C */
};

class cSnd {
public:
    void InitStage(); /* does nothing */
    enum {
        VOL_BGM = 3, /* m_Vol */
        VOL_NUM = 5,
        SE_MAX = 64,
        SE_DATA_MAX = 52,
        SE_DATA_FREE = 20, /* from here on for data that is already in memory */
        BGM_MAX = 16,
        BGM_DATA_MAX = 2,
        STOP_MAX = 8,
        LOG_MAX = 16
    };
    /* m_SuspendFlag. GUESS: the names */
    enum {
        SUSPEND_EVENT_BGM = 0x10000000, /* a scene has its own music */
        SUSPEND_SE = 0x4000000,
        SUSPEND_FADE_OUT = 0x800000,
        SUSPEND_START = 0x400000,
        SUSPEND_ROOM_BGM = 0x200000, /* the room has its music */
        SUSPEND_DIE = 0x100000
    };
    /* m_ListenerKind: where the sounds are heard. GUESS: the names */
    enum {
        LISTENER_CAMERA,
        LISTENER_PLAYER,
        LISTENER_MIDDLE /* between both */
    };
    /* SearchSe */
    enum {
        SEARCH_WAIT,
        SEARCH_PLAY,
        SEARCH_OLDEST
    };

    /* one of the last sounds that were called for. GUESS: the names */
    struct SE_LOG {
        SE_LOG() { Clear(); }
        void Clear();

        s16 m_Blk;    /* 0x0 */
        s16 m_No;     /* 0x2 */
        cObj *m_pObj; /* 0x4 */
    };

    /* GUESS: the names of the functions of this first part */
    cSnd();
    void Init();
    void LoadModule();
    void InitDriver();
    void InitWork();
    void End();
    void InitData();
    void InitAdx();
    void SetEfx(int no); /* a line of SndEfxTbl */
    void MoveDriver();
    void Move();
    void endMove(); /* does nothing. GUESS: the name */
    void MoveData();
    void MoveSe();
    void execIntr(); /* in the interrupt of the picture or of the timer */
    void SeFadeOutScene();
    void LoadCommon();
    void InitRoom();
    void StartRoom();
    void FadeOutRoom();
    bool IsRoomSilent(); /* all sounds of the room have ended */
    void EndRoom();
    int CheckSeArea(f32 *pos);
    void MoveVol();
    void ClearRoomData();
    void SetSescr(u32 *data);
    void MoveSescr();
    int IsSescrStop();
    void MoveListener();
    void EmDataRelease();
    int GetSeId(int id);     /* enemies of one kind share their sounds */
    int GetEmDataNo(int id); /* -1: not there */
    int GetFreeEmDataNo();
    int SeFileLoad(int no, char *name);
    int SeFileLoad(int no, int id);
    void SeFadeOutBlk(s16 blk, s16 time);
    int CheckSeLog(s16 blk, s16 no, cObj *pObj, s16 min, s16 max, int num);
    void AddSeLog(s16 blk, s16 no, cObj *pObj);
    void SeReleaseObj(cObj *pObj);
    void SeStopBlk(int blk, int keep);
    cSe *GetFreeSe();
    cSe *SearchSe(eSndId id);
    cSe *SearchSe(cSe *pExcept, s16 blk, s16 no, int how, int time);
    int GetFreeDataNo();
    int SearchDataNo(u32 *data);
    cSe *GetSe(int no);
    cBgm *GetBgm(int no);

    void DieDemoStart();
    int EmSeCheck(eObjId id);
    /* 0: no sound */
    int SeCall(eSeBlk blk, s16 no, s16 vol, s16 pan, u32 attr, int wait);
    int SeCall(eSeBlk blk, s16 no, f32 *pos, u32 attr, int wait);
    int SeCall(eSeBlk blk, s16 no, cObj &obj, cObj *pOwner, cParts *pParts, u32 attr, int wait);
    void SeStop(eSndId id);
    int SeFadeOut(eSndId id, s16 time);
    int SeEndCk(eSndId id);
    cSeData *GetSeData(int no);
    void SetSeHead();           /* the areas of the sounds of a room; 0: it has none */
    void SetBgmHead();          /* those of the music */
    int SeDataLoad(eObjId id); /* the sounds of an enemy; returns their number for GetSeData, -1: none */
    void SeDataRelease(int no);
    int SeDataLoad(u32 *data);   /* GUESS: the names of these two */
    void SeDataDelete(int no);
    int SeDataLoadCk(int no);    /* 1: they are there, or there are none */
    int SeDataReleaseCk(int no); /* 1: they are gone */
    void SetBgmTblNo(u32 attr, int no);
    void SetBgmDefAttr(u32 attr, f32 time);
    void BgmControl();
    void SetBgmState(eBgmState state);
    void BattleBgmAllPause(f32 time);
    void BattleBgmAllPauseOff(f32 time); /* GUESS: the name */
    void BgmEventSet(eBgmReqNo no, int prm0, int prm1);
    void BgmEventStart(eBgmReqNo no, int prm0, int prm1);
    void BgmEventFade(eBgmReqNo no, f32 time, f32 vol, f32 outRate); /* outRate: for the volume at the output, below 0: it stays */
    int BgmEventCheck(eBgmReqNo no); /* GUESS: the name; 1: it is there */
    void BgmEventStop(bool isKeepEvent); /* the music from before comes back; isKeepEvent: that of the scene is not stopped */
    void BgmEvDataInit(u32 no);
    void BgmEvDataEnd();
    int BgmEvDataCheck();
    void BgmEvCutSet(int cut);
    int BgmEvCutCheck(int cut);
    int BgmEvSet(eBgmPt pt, eBgmReqNo no);
    int BgmEvStart(eBgmPt pt, eBgmReqNo no, int wait); /* 0: it could not begin */
    void BgmEvPause(eBgmPt pt, eBgmReqNo no);
    void BgmEvReStart(eBgmPt pt, eBgmReqNo no, int wait);
    void BgmEvFadeSet(eBgmPt pt, eBgmReqNo no, f32 vol, f32 time, f32 outRate);
    void BgmEvAllSuspend(f32 time);
    void BgmEvAllSignal(f32 time);
    void BgmFadeOutAll(f32 time, eBgmPt pt, eBgmReqNo except); /* all of pt but this one */
    void BgmHitBeSet(bool on, u16 no);
    void SetBgmLevel(int blk, eBgmReqNo no, int level, f32 time);
    cBgmData *GetBgmData(int no);
    BGM_LEVEL *GetBgmLevel(int no);
    BGM_TRACK *GetBgmTrack(int no);
    s16 *GetBgmTrackVol(int no);
    u32 GetBgmAttr();

    /* GUESS: the names of all these */
    BGM_ROOM_ATTR *GetBgmRoomAttr(int no, int *pNum); /* 0: there are none */
    void SetBgmRoomAttr(u32 attr, int no, f32 time);  /* no: the room, its high byte the line of the list */
    void SetBgmAttr(u32 attr, f32 time);
    void AddBgmAttr(u32 attr);
    void ClearBgmAttr(u32 attr);
    void AddBgmDefAttr(u32 attr);
    void ClearBgmDefAttr(u32 attr);
    void SetBgmOutTime(f32 time);
    int IsEmThere(int id); /* alive */
    void ChangeRoomBgm();          /* in a new room */
    int GetRoomBgmNo(u16 roomNo);
    void MoveRoomBgm();
    void MoveBgmHit();
    f32 GetBgmVolAdd();
    void BgmEvFadeOut(eBgmPt pt, eBgmReqNo no);
    int GetEmBgmNo();      /* BGM_REQ_ROOM: no enemy has a piece of his own */
    int BgmEvIsReady(eBgmPt pt, eBgmReqNo no);
    cBgm *GetFreeBgm();    /* 0: all are in use */
    cBgm *SearchBgm(int blk, int no);

    void SetVol(int no, f32 vol, f32 add) {
        m_VolEnd[no] = vol;
        m_VolAdd[no] = add;
    }

    /* GUESS: the names */
    f32 *getListenerPos() { return m_ListenerPos; }
    sceVu0FVECTOR *getListenerMtx() { return m_ListenerMtx; }

    f32 m_OutVol[3];             /* 0x000 GUESS: for the kinds of long sounds, 0 to 127 */
    f32 m_OutVol2[3];            /* 0x00C GUESS: a second factor */
    cBgm *m_pBgmTop;             /* 0x018 */
    cSe *m_pSeTop;               /* 0x01C */
    SE_HEAD *m_pSeHead;          /* 0x020 */
    BGM_HEAD *m_pBgmHead;        /* 0x024 */
    u32 *m_pSescrData;           /* 0x028 */
    cSescr *m_pSescrTop;         /* 0x02C */
    BGM_TBL *m_pBgmTbl;          /* 0x030 GUESS: the name */
    cSe *m_pSe;                  /* 0x034 */
    cBgm *m_pBgm;                /* 0x038 */
    cSeData *m_pSeData;          /* 0x03C */
    cBgmData *m_pBgmData;        /* 0x040 */
    int field_0x044;             /* 0x044 */
    int field_0x048;             /* 0x048 */
    u8 field_0x04c[0x4];         /* 0x04C */
    u32 m_BgmAttr;               /* 0x050 */
    u32 m_OldBgmAttr;            /* 0x054 */
    u32 m_BgmDefAttr;            /* 0x058 */
    u32 field_0x05c;             /* 0x05C */
    f32 m_Vol[VOL_NUM];          /* 0x060 goes to m_VolEnd in steps */
    f32 m_VolEnd[VOL_NUM];       /* 0x074 */
    f32 m_VolAdd[VOL_NUM];       /* 0x088 */
    f32 m_DefVol;                /* 0x09C of the music, m_VolEnd without an area */
    f32 m_DefVolAdd;             /* 0x0A0 */
    int field_0x0a4;             /* 0x0A4 */
    int field_0x0a8;             /* 0x0A8 */
    u32 m_SuspendFlag;           /* 0x0AC SUSPEND_... */
    u32 m_SuspendFlag2;          /* 0x0B0 GUESS: the same for the next frame */
    sceVu0FVECTOR m_ListenerPos; /* 0x0C0 */
    f32 m_ListenerMtx[4][4];     /* 0x0D0 */
    int m_ListenerKind;          /* 0x110 */
    int field_0x114;             /* 0x114 */
    int m_LevelBlk;              /* 0x118 SetBgmLevel, for this piece of music */
    int m_LevelNo;               /* 0x11C */
    int m_Level;                 /* 0x120 */
    f32 m_LevelTime;             /* 0x124 */
    int m_RoomBgmNo;             /* 0x128 the piece of the room */
    s16 field_0x12c;             /* 0x12C */
    int m_EfxNo;                 /* 0x130 */
    int m_ChangeWait;            /* 0x134 frames until the next piece begins */
    int m_RoomBgmWait;           /* 0x138 frames until MoveRoomBgm begins */
    int m_BgmState;              /* 0x13C eBgmState */
    int m_StopId[STOP_MAX];      /* 0x140 SeStop: faded out once more in the next frame */
    SE_LOG m_SeLog[LOG_MAX];     /* 0x160 */
    int m_SeLogNo;               /* 0x1E0 the last one */
};

extern cSnd Snd;
void SetBgmTbl(u16 roomNo, eBgmReqNo no, eBgmState state);

#endif
