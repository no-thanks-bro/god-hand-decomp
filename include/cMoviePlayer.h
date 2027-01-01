/* One film that is played. */
#ifndef CMOVIEPLAYER_H
#define CMOVIEPLAYER_H

#include "types.h"
#include "mwply.h"

/* what is known of a film before it starts. GUESS: the name */
struct MOVIE_SET {
    enum {
        FLAG_DRAW = 0x1,           /* it goes to the screen, else others use the picture */
        FLAG_NO_PAUSE = 0x2,       /* it plays at once, else it waits for PauseOff */
        FLAG_LOOP = 0x4,           /* GUESS */
        FLAG_CONVERT = 0x8,        /* the picture is copied into m_pBuf */
        FLAG_LUMI_10 = 0x10,       /* GUESS: for the setting of the transparent parts */
        FLAG_STOP_GAME = 0x20,     /* the game stands still meanwhile */
        FLAG_TIM2 = 0x40,          /* the picture is a file in the TIM2 format */
        FLAG_CAN_SKIP = 0x40000000, /* a button ends it after the first second */
        FLAG_WORK = 0x80000000     /* the library gets one more piece of memory */
    };

    const char *path; /* 0x00 */
    u16 w;            /* 0x04 size of the film */
    u16 h;            /* 0x06 */
    u16 x;            /* 0x08 place on the screen */
    u16 y;            /* 0x0A */
    u16 dispW;        /* 0x0C size on the screen */
    u16 dispH;        /* 0x0E */
    int bps;          /* 0x10 bits per second */
    int compo;        /* 0x14 MWPLY_COMPO_... */
    int ftype;        /* 0x18 kind of file */
    int bufFmt;       /* 0x1C MWPLY_BUF_... */
    int framePool;    /* 0x20 pictures that the library works on */
    int vol;          /* 0x24 */
    int volSurround;  /* 0x28 instead of vol when the sound goes out in mode 2 */
    u32 flag;         /* 0x2C */
};

/* GUESS: the name of this class; the game has none for it */
class cMoviePlayer {
public:
    enum eStep {
        STEP_PLAY = 0,
        STEP_STOP = 1,
        STEP_FREE = 2
    };
    enum {
        PACKET_NUM = 2,
        STRIP_W = 16, /* the picture goes to the GS in strips of this width */
        FRAME_SKIP = 30 /* before it a film cannot be skipped */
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
    int Start(const MOVIE_SET *pSet); /* 0: it could not begin */
    int Setup(const MOVIE_SET *pSet);
    int Create();
    void Free();
    int GetStat(); /* eStat */
    void Stop();   /* it ends in the next Move */
    void PauseOff();
    int GetFrame();   /* 1: there is a picture */
    int GetFrameNo();
    void SetPicture(); /* the picture goes to the screen */
    void InitPacket(int no);
    void CopyPicture(u8 *pSrc, int w, int h, u8 *pDst, int pitch, int unused); /* from blocks of 16 by 16 to lines */
    void CopyBlock(u8 *pDst, u8 *pSrc, int w);
    void WaitDma(); /* until the channels that D_PCR names are done */

    u8 isUse() {
        if (m_Ply) {
            return 1;
        }
        return 0;
    }

    /* the lines of the picture that are seen */
    s16 GetPictureH() { return m_Compo == MWPLY_COMPO_ALPHA ? m_H / 2 : m_H; }

    MWPLY m_Ply;                /* 0x00 0: no film */
    void *m_pWork;              /* 0x04 */
    MWPLY_FRAME *m_pFrame;      /* 0x08 */
    u64 *m_pPacket[PACKET_NUM]; /* 0x0C for even and odd frames */
    u8 *m_pBuf;                 /* 0x14 */
    u8 *m_pPicture;             /* 0x18 */
    s16 m_W;                    /* 0x1C */
    s16 m_H;                    /* 0x1E */
    s16 m_X;                    /* 0x20 */
    s16 m_Y;                    /* 0x22 */
    s16 m_DispW;                /* 0x24 */
    s16 m_DispH;                /* 0x26 */
    int m_Compo;                /* 0x28 MWPLY_COMPO_... */
    int m_FileType;             /* 0x2C */
    int m_BufFmt;               /* 0x30 MWPLY_BUF_... */
    int m_Bps;                  /* 0x34 */
    int m_FramePool;            /* 0x38 */
    int m_Flag;                 /* 0x3C */
    s16 m_LumiMin;              /* 0x40 GUESS: for MWPLY_COMPO_LUMI */
    s16 m_LumiMax;              /* 0x42 */
    f32 m_Vol;                  /* 0x44 */
    f32 m_VolStart;             /* 0x48 */
    f32 m_VolRate;              /* 0x4C where m_Vol goes, against m_VolStart */
    f32 m_VolTime;              /* 0x50 frames until it is there */
    u8 field_0x54[4];           /* 0x54 */
    int m_FrameNo;              /* 0x58 */
    int m_LastFrameNo;          /* 0x5C */
    int m_Step;                 /* 0x60 eStep */
    char m_Path[0x40];          /* 0x64 */
    int m_Stat;                 /* 0xA4 eStat */
    void *m_pWork2;             /* 0xA8 */
};

#endif
