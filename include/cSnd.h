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

class cBgmData;
class cSeData;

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

    u8 field_0x000[0xAC];  /* 0x000 */
    u32 field_0x0ac;       /* 0x0AC */
    u32 field_0x0b0;       /* 0x0B0 */
    u8 field_0x0b4[0x88];  /* 0x0B4 */
    int m_BgmState;        /* 0x13C eBgmState */
    u8 field_0x140[0xA4];  /* 0x140 */
};

extern cSnd Snd;

#endif
