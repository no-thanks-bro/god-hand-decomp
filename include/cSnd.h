/* The sounds and the music. */
#ifndef CSND_H
#define CSND_H

#include "types.h"
#include "cObj.h"

class cParts;

/* a block of sounds */
enum {
    SE_BLK_NUM = 52 /* GUESS */
};
enum eSeBlk {
    SE_BLK_0,
    SE_BLK_EM, /* that of the enemy who makes the sound */
    SE_BLK_2
};

/* sounds of SE_BLK_0 */
enum {
    SE_NO_DECIDE = 0x15E,
    SE_NO_CURSOR = 0x15F,
    SE_NO_BEEP = 0x160, /* that cannot be chosen */
    SE_NO_CANCEL = 0x161,
    SE_NO_PHOTO = 0x164 /* GUESS: the picture of a page changes */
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
    BGM_STATE_3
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
    BGM_REQ_0
};

class cBgm;
class cBgmData;
class cSeData;
class cSe;
class cSescr;
struct BGM_HEAD;

/* GUESS: the names */
struct SE_AREA {
    u8 field_0x00[0x2C]; /* 0x00 */
    int m_In;            /* 0x2C: what counts inside of it */
    int field_0x30;      /* 0x30 */
    int m_Off;           /* 0x34: not looked at */
};

/* what a room says about its sounds (SEH). GUESS: the name */
struct SE_HEAD {
    char m_Name[4]; /* 0x00 */
    f32 m_Version;  /* 0x04 */
    u8 m_AreaNum;   /* 0x08 */
    s8 m_AreaOut;   /* 0x09: what counts outside of all areas */
    u8 field_0x0a[2]; /* 0x0A */
    int m_MemSize;  /* 0x0C */
    int m_EfxNo;    /* 0x10: cSnd::SetEfx */
    u8 field_0x14[0xC]; /* 0x14 */
    SE_AREA m_Area[1];  /* 0x20: m_AreaNum of them, the last one counts first */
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
    int m_Top;     /* 0x8: GetBgmTrackVol, for level 0 */
    f32 m_Time;    /* 0xC: frames of the change to another level */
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
        SUSPEND_SE = 0x4000000,
        SUSPEND_FADE_OUT = 0x800000,
        SUSPEND_START = 0x400000,
        SUSPEND_DIE = 0x100000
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
    void MoveData();
    void MoveSe();
    void SeFadeOutScene();
    void LoadCommon();
    void InitRoom();
    void StartRoom();
    void FadeOutRoom();
    int IsRoomSilent(); /* 1: all sounds of the room have ended */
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
    cSe *SearchSe(cSe *except, s16 blk, s16 no, int how, int time);
    int GetFreeDataNo();
    int SearchDataNo(u32 *data);
    cSe *GetSe(int no);
    cBgm *GetBgm(int no);

    void DieDemoStart();
    int EmSeCheck(eObjId id);
    /* 0: no sound */
    int SeCall(eSeBlk blk, s16 no, s16 a, s16 b, u32 c, int d);
    int SeCall(eSeBlk blk, s16 no, f32 *pos, u32 a, int b);
    int SeCall(eSeBlk blk, s16 no, cObj &obj, cObj *owner, cParts *parts, u32 a, int b);
    void SeStop(eSndId id);
    int SeFadeOut(eSndId id, s16 a);
    int SeEndCk(eSndId id);
    cSeData *GetSeData(int no);
    int SeDataLoad(eObjId id); /* the sounds of an enemy; returns their number for GetSeData, -1: none */
    void SeDataRelease(int no);
    int SeDataLoad(u32 *data);   /* GUESS: the names of these two */
    void SeDataDelete(int no);
    int SeDataLoadCk(int no);    /* 1: they are there, or there are none */
    int SeDataReleaseCk(int no); /* 1: they are gone */
    void SetBgmTblNo(u32 a, int b);
    void SetBgmDefAttr(u32 a, f32 b);
    void BgmControl();
    void SetBgmState(eBgmState state);
    void BattleBgmAllPause(f32 a);
    void BattleBgmAllPauseOff(f32 a); /* GUESS: the name */
    void BgmEventSet(eBgmReqNo no, int a, int b);
    void BgmEventStart(eBgmReqNo no, int a, int b);
    void BgmEventFade(eBgmReqNo no, f32 a, f32 b, f32 c);
    int BgmEventCheck(eBgmReqNo no); /* GUESS: the name; 1: it is there */
    void BgmEventStop(bool a);
    void BgmEvDataInit(u32 a);
    void BgmEvDataEnd();
    int BgmEvDataCheck();
    void BgmEvCutSet(int cut);
    int BgmEvCutCheck(int cut);
    int BgmEvSet(eBgmPt pt, eBgmReqNo no);
    int BgmEvStart(eBgmPt pt, eBgmReqNo no, int a); /* 0: it could not begin */
    void BgmEvPause(eBgmPt pt, eBgmReqNo no);
    void BgmEvReStart(eBgmPt pt, eBgmReqNo no, int a);
    void BgmEvFadeSet(eBgmPt pt, eBgmReqNo no, f32 a, f32 b, f32 c);
    void BgmEvAllSuspend(f32 a);
    void BgmEvAllSignal(f32 a);
    void BgmFadeOutAll(f32 a, eBgmPt pt, eBgmReqNo except); /* all of pt but this one */
    void BgmHitBeSet(bool on, u16 a);
    void SetBgmLevel(int a, eBgmReqNo no, int b, f32 c);
    cBgmData *GetBgmData(int no);
    BGM_LEVEL *GetBgmLevel(int no);
    BGM_TRACK *GetBgmTrack(int no);
    s16 *GetBgmTrackVol(int no);
    u32 GetBgmAttr();

    void SetVol(int no, f32 vol, f32 add) {
        m_VolEnd[no] = vol;
        m_VolAdd[no] = add;
    }

    f32 m_OutVol[3];       /* 0x000 GUESS: for the kinds of long sounds, 0 to 127 */
    f32 m_OutVol2[3];      /* 0x00C GUESS: a second factor */
    cBgm *m_pBgmTop;       /* 0x018 */
    cSe *m_pSeTop;         /* 0x01C */
    SE_HEAD *m_pSeHead;    /* 0x020 */
    u32 *m_pBgmHead;       /* 0x024 */
    u32 *m_pSescrData;     /* 0x028 */
    cSescr *m_pSescrTop;   /* 0x02C */
    int field_0x030;       /* 0x030 */
    cSe *m_pSe;            /* 0x034 */
    cBgm *m_pBgm;          /* 0x038 */
    cSeData *m_pSeData;    /* 0x03C */
    cBgmData *m_pBgmData;  /* 0x040 */
    int field_0x044;       /* 0x044 */
    u8 field_0x048[0x8];   /* 0x048 */
    u32 m_BgmAttr;         /* 0x050 */
    u8 field_0x054[0x4];   /* 0x054 */
    u32 field_0x058;       /* 0x058 */
    u32 field_0x05c;       /* 0x05C */
    f32 m_Vol[VOL_NUM];    /* 0x060: goes to m_VolEnd in steps */
    f32 m_VolEnd[VOL_NUM]; /* 0x074 */
    f32 m_VolAdd[VOL_NUM]; /* 0x088 */
    f32 field_0x09c;       /* 0x09C */
    f32 field_0x0a0;       /* 0x0A0 */
    int field_0x0a4;       /* 0x0A4 */
    int field_0x0a8;       /* 0x0A8 */
    u32 m_SuspendFlag;     /* 0x0AC SUSPEND_... */
    u32 m_SuspendFlag2;    /* 0x0B0 GUESS: the same for the next frame */
    u8 field_0x0b4[0xC];   /* 0x0B4 */
    f32 m_ListenerPos[4];  /* 0x0C0 */
    f32 m_ListenerMtx[4][4]; /* 0x0D0 */
    int m_ListenerKind;    /* 0x110 */
    int field_0x114;       /* 0x114 */
    int m_LevelBlk;        /* 0x118: SetBgmLevel, for this piece of music */
    int m_LevelNo;         /* 0x11C */
    int m_Level;           /* 0x120 */
    f32 m_LevelTime;       /* 0x124 */
    int field_0x128;       /* 0x128 */
    s16 field_0x12c;       /* 0x12C */
    int m_EfxNo;           /* 0x130 */
    u8 field_0x134[0x8];   /* 0x134 */
    int m_BgmState;        /* 0x13C eBgmState */
    int m_StopId[STOP_MAX]; /* 0x140 SeStop: faded out once more in the next frame */
    SE_LOG m_SeLog[LOG_MAX]; /* 0x160 */
    int m_SeLogNo;         /* 0x1E0 the last one */
};

extern cSnd Snd;

#endif
