/* The sounds and the music. */
#ifndef CSND_H
#define CSND_H

#include "types.h"

class cObj;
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

class cSnd {
public:
    /* 0: no sound */
    int SeCall(eSeBlk blk, s16 no, s16 a, s16 b, u32 c, int d);
    int SeCall(eSeBlk blk, s16 no, f32 *pos, u32 a, int b);
    int SeCall(eSeBlk blk, s16 no, cObj &obj, cObj *owner, cParts *parts, u32 a, int b);
    void SeStop(eSndId id);
    int SeFadeOut(eSndId id, s16 a);
    int SeEndCk(eSndId id);
    void SetBgmState(eBgmState state);

    u8 field_0x000[0x13C]; /* 0x000 */
    int m_BgmState;        /* 0x13C eBgmState */
    u8 field_0x140[0xA4];  /* 0x140 */
};

extern cSnd Snd;

#endif
