/* The sounds and the music. */
#ifndef CSND_H
#define CSND_H

#include "types.h"
#include "cObj.h"

class cParts;

/* a block of sounds */
enum eSeBlk {
    SE_BLK_0,
    SE_BLK_EM, /* that of the enemy who makes the sound */
    SE_BLK_2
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
    BGM_REQ_NONE = -1, /* GUESS */
    BGM_REQ_0
};

class cBgm;
class cBgmData;
class cSeData;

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
    void BgmEventSet(eBgmReqNo no, int a, int b);
    void BgmEventStart(eBgmReqNo no, int a, int b);
    void BgmEventFade(eBgmReqNo no, f32 a, f32 b, f32 c);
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

    f32 m_OutVol[3];       /* 0x000 GUESS: for the kinds of long sounds, 0 to 127 */
    f32 m_OutVol2[3];      /* 0x00C GUESS: a second factor */
    cBgm *m_pBgmTop;       /* 0x018 */
    u8 field_0x01c[0x34];  /* 0x01C */
    u32 m_BgmAttr;         /* 0x050 */
    u8 field_0x054[0x18];  /* 0x054 */
    f32 m_BgmVol;          /* 0x06C */
    u8 field_0x070[0x3C];  /* 0x070 */
    u32 field_0x0ac;       /* 0x0AC */
    u32 field_0x0b0;       /* 0x0B0 */
    u8 field_0x0b4[0x64];  /* 0x0B4 */
    int m_LevelBlk;        /* 0x118: SetBgmLevel, for this piece of music */
    int m_LevelNo;         /* 0x11C */
    int m_Level;           /* 0x120 */
    f32 m_LevelTime;       /* 0x124 */
    u8 field_0x128[0x14];  /* 0x128 */
    int m_BgmState;        /* 0x13C eBgmState */
    u8 field_0x140[0xA4];  /* 0x140 */
};

extern cSnd Snd;

#endif
