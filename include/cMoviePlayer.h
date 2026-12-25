/* One film that is played. */
#ifndef CMOVIEPLAYER_H
#define CMOVIEPLAYER_H

#include "types.h"
#include "mwply.h"

/* what is known of a film before it starts. GUESS: the name */
struct MOVIE_SET {
    enum {
        FLAG_NO_PAUSE = 0x2,       /* it plays at once, else it waits for PauseOff */
        FLAG_STOP_GAME = 0x20,     /* the game stands still meanwhile */
        FLAG_CAN_SKIP = 0x40000000 /* a button ends it after the first second */
    };

    const char *path; /* 0x00 */
    u16 w;            /* 0x04 size of the film */
    u16 h;            /* 0x06 */
    u16 x;            /* 0x08 place on the screen */
    u16 y;            /* 0x0A */
    u16 dispW;        /* 0x0C size on the screen */
    u16 dispH;        /* 0x0E */
    int bps;          /* 0x10 bits per second */
    int field_0x14;   /* 0x14 */
    int field_0x18;   /* 0x18 */
    int field_0x1c;   /* 0x1C */
    int field_0x20;   /* 0x20 */
    int vol;          /* 0x24 */
    int volSurround;  /* 0x28 instead of vol when the sound goes out in mode 2 */
    u32 flag;         /* 0x2C */
};

/* GUESS: the name of this class; the game has none for it */
class cMoviePlayer {
public:
    enum eStep {
        STEP_PLAY = 0,
        STEP_STOP = 1
    };

    /* what the library says about a film */
    enum eStat {
        STAT_STOP = 0,
        STAT_PREP = 1,
        STAT_PLAYING = 2,
        STAT_DECEND = 3, /* GUESS */
        STAT_PLAYEND = 4,
        STAT_ERROR = 5 /* GUESS */
    };

    cMoviePlayer();

    void Release();
    void Move();
    int Start(const MOVIE_SET *set); /* 0: it could not begin */
    int Setup(const MOVIE_SET *set);
    void Free();
    int GetStat(); /* eStat */
    void Stop();   /* it ends in the next Move */
    void PauseOff();

    u8 isUse() {
        if (m_Ply) {
            return 1;
        }
        return 0;
    }

    MWPLY m_Ply;          /* 0x00 0: no film */
    void *m_pWork[4];     /* 0x04 */
    void *m_pBuf;         /* 0x14 */
    void *m_pPicture;     /* 0x18 */
    u16 m_W;              /* 0x1C */
    u16 m_H;              /* 0x1E */
    u16 m_X;              /* 0x20 */
    u16 m_Y;              /* 0x22 */
    u16 m_DispW;          /* 0x24 */
    u16 m_DispH;          /* 0x26 */
    int field_0x28;       /* 0x28 */
    int field_0x2c;       /* 0x2C */
    int field_0x30;       /* 0x30 */
    int m_Bps;            /* 0x34 */
    int field_0x38;       /* 0x38 */
    u32 m_Flag;           /* 0x3C */
    s16 field_0x40;       /* 0x40 */
    s16 field_0x42;       /* 0x42 */
    f32 m_Vol;            /* 0x44 */
    f32 m_VolStart;       /* 0x48 */
    f32 field_0x4c;       /* 0x4C */
    f32 field_0x50;       /* 0x50 */
    u8 field_0x54[4];     /* 0x54 */
    int m_FrameNo;        /* 0x58 */
    int m_LastFrameNo;    /* 0x5C */
    int m_Step;           /* 0x60 eStep */
    char m_Path[0x40];    /* 0x64 */
    int m_Stat;           /* 0xA4 eStat */
    void *field_0xa8;     /* 0xA8 */
};

#endif
