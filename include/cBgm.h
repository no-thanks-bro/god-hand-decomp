/* A piece of music that plays. cSnd has 16 of them; those in use are in a list that begins at cSnd::m_pBgmTop. */
#ifndef CBGM_H
#define CBGM_H

#include "types.h"
#include "cAdx.h"

class cBgmData;
struct BGM_LEVEL;
struct BGM_TRACK;

/* what a piece of music begins with. GUESS: the names */
struct BGM_PARAM {
    int no;    /* 0x0: number in its block */
    int kind;  /* 0x4: cBgm::KIND_... */
    u32 attr;  /* 0x8: it plays only while cSnd::GetBgmAttr has one of these bits */
    u16 prm0;  /* 0xC: their meaning depends on the kind */
    u16 prm1;  /* 0xE */
};

class cBgm : public cAdx {
public:
    enum {
        AFS_NO = 0x80, /* number of the AFS file of block 0 */
        NO_MAX = 0x38,
        TRK_MAX = 2,
        END_WAIT = 60
    };
    /* m_Kind. GUESS: the names */
    enum {
        KIND_NONE,     /* not in use */
        KIND_EVENT,
        KIND_TRACK,    /* the level sets the volume of each track */
        KIND_LEVEL,    /* plays only on one level */
        KIND_ONE_SHOT,
        KIND_EVENT_2   /* the same as KIND_EVENT */
    };
    enum {
        STEP_WAIT,
        STEP_PLAY,
        STEP_FADE_OUT
    };
    /* m_Flag */
    enum {
        FLAG_STANDBY = 0x1,       /* waits for Signal */
        FLAG_VOL_AT_ONCE = 0x2,   /* the tracks begin with their volume, without a fade */
        FLAG_OUT_TIME = 0x4,      /* m_OutTime counts, for this frame */
        FLAG_LEVEL_SET = 0x8,     /* the level is that of cSnd::SetBgmLevel */
        FLAG_STOP = 0x100,
        /* it was made silent, and may go on when the cause is over. GUESS: the names of the next eight */
        FLAG_OFF_ALL = 0x800,     /* cSnd::BgmEvAllSuspend */
        FLAG_OFF_EVENT = 0x1000,  /* a scene has its own music */
        FLAG_OFF_AREA = 0x4000,   /* an area has its own music, BGM_HIT::m_IsAlone */
        FLAG_OFF_DIE = 0x10000,   /* the player has died */
        FLAG_LOW = 0x20000,       /* the music of the room is quieter, cSnd::SUSPEND_START */
        FLAG_LOW_END = 0x40000,   /* and as loud as before */
        FLAG_SUSPEND_0 = 0x80000,
        FLAG_SUSPEND_1 = 0x100000,
        FLAG_RESUME_0 = 0x200000, /* goes on after FLAG_SUSPEND_0; nothing asks for it and the next one */
        FLAG_RESUME_1 = 0x400000,
        FLAG_SUSPEND = FLAG_SUSPEND_0 | FLAG_SUSPEND_1,
        FLAG_HOLD = 0x1FF00       /* with one of these it does not begin */
    };

    cBgm();
    virtual ~cBgm();

    int IsUse();
    void Init();
    void Link();
    void Unlink();
    void Move();
    int Set(int blk, BGM_PARAM *pParam, u32 flag);
    int Change(BGM_PARAM *pParam, u32 flag);
    int Start(int blk, int no, int kind, u32 attr, int prm0, int prm1);
    int Standby(int blk, int no, int kind, u32 attr, int prm0, int prm1);
    int IsReady(); /* 0: Standby still reads */
    void Signal();
    void Stop();
    int UpdateLevel(); /* 1: the level is or was that of cSnd::SetBgmLevel */
    void MoveLevel();
    void MoveTrack();
    void MoveEvent();
    void MoveOneShot();
    int Play();
    void FadeIn(f32 time);
    void FadeOut(f32 time);
    void Fade(f32 vol, f32 time);
    void Suspend(u32 flag, f32 time);
    void Resume(u32 set, u32 clear, f32 time);

    void ClearFlag(u32 flag) { m_Flag &= ~flag; }
    int GetBlk() { return m_BlkAfsNo - AFS_NO; }
    int GetUser(int no) { return m_User[no]; }

    cBgm *m_pPrev;         /* 0x84 */
    cBgm *m_pNext;         /* 0x88 */
    int m_BlkAfsNo;        /* 0x8C */
    int m_BgmNo;           /* 0x90 */
    int m_Kind;            /* 0x94 */
    u32 m_Flag;            /* 0x98 */
    u32 m_Attr;            /* 0x9C */
    s16 m_Prm0;            /* 0xA0 */
    s16 m_Prm1;            /* 0xA2 */
    BGM_LEVEL *m_pLevel;   /* 0xA4 */
    BGM_TRACK *m_pTrack;   /* 0xA8 */
    int m_PlayLevel;       /* 0xAC: that it plays with */
    int m_Step;            /* 0xB0 */
    int m_Wait;            /* 0xB4 */
    cBgmData *m_pData;     /* 0xB8 */
    int m_Level;           /* 0xBC */
    int m_OldLevel;        /* 0xC0 */
    f32 m_OutTime;         /* 0xC4 */
    f32 m_SuspendTime;     /* 0xC8 */
    f32 m_VolEnd[TRK_MAX]; /* 0xCC: of each track */
    f32 m_VolAdd[TRK_MAX]; /* 0xD4: per frame */
};

#endif
