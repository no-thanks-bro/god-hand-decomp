/* A player for a long sound of the sound driver: an ADX or AIX file inside of an AFS file. */
#ifndef CADX_H
#define CADX_H

/* GUESS: the names of the types, of their members and of the methods */

/* one long sound of a block */
struct SDE_LONG_TBL {
    unsigned int getOutType() { return m_Kind & 3; }
    unsigned int getChNum() { return (m_Kind >> 2) & 3; } /* 1 mono, 2 or 0 stereo */

    enum {
        SRD_MAX = 2 /* getChNum: from here on never in surround */
    };

    unsigned short field_0x00;     /* 0x00 */
    unsigned short m_FileNo;       /* 0x02: in the AFS file */
    unsigned short m_UpTime;       /* 0x04: of a fade, in frames */
    unsigned short m_DownTime;     /* 0x06 */
    unsigned short m_SmpRate;      /* 0x08 */
    unsigned char m_TrkMax;        /* 0x0A */
    unsigned char m_Kind;          /* 0x0B: bits 0 and 1: which volumes of the game count, 2 and 3: channels */
    unsigned char m_Vol;           /* 0x0C: 0 to 127 */
    unsigned char m_SrdVol;        /* 0x0D: the same for surround output */
    unsigned char field_0x0e;      /* 0x0E */
    unsigned char m_BufTime;       /* 0x0F: seconds that the buffer holds */
    unsigned char m_Mem;           /* 0x10: plays from memory, not from the AFS file */
    unsigned char m_User[0xF];     /* 0x11 */
};

struct SDE_LONG_HED {
    unsigned int m_Num;            /* 0x0: files in the AFS file */
    SDE_LONG_TBL *m_pTbl;          /* 0x4: in the file: counted from the header */
    void *m_pMem;                  /* 0x8: the sounds that play from memory */
    unsigned char m_SetFlag;       /* 0xC: the two are pointers already */
};

enum {
    SDE_LONG_BLK_MAX = 50, /* GUESS: two more than SDE_ISS_BLK_MAX, by the room in the memory */
    SDE_LONG_AFS = 0x82 /* number of the AFS file with the long sounds of block 0 */
};

/* what plays an ADX file */
struct ADX_WORK {
    int create(int rate, int time, int mem, int srd);
    void release();
    int standby(int afs, SDE_LONG_TBL *pTbl, void *pMem, int srd);
    int play(int afs, SDE_LONG_TBL *pTbl, void *pMem, int srd);
    void stop();
    void pause();
    void pauseOff();
    void setOutVol(float vol, int type);
    void setFade(float vol, float time);
    void setPan(int ch, int pan);
    void setPos(int x, int y);
    int getStat();
    void setReloadTime(float time);

    void *m_Handle;                /* 0x00 */
    void *m_pWork;                 /* 0x04 */
    int m_WorkSize;                /* 0x08 */
    int m_SmpRate;                 /* 0x0C */
    int m_ChNum;                   /* 0x10 */
    float m_FadeVol;               /* 0x14: goes to m_FadeEnd in m_FadeTime frames */
    float m_FadeEnd;               /* 0x18 */
    float m_FadeTime;              /* 0x1C */
    float m_Vol;                   /* 0x20 */
    float m_UpTime;                /* 0x24: for a fade without a time */
    float m_DownTime;              /* 0x28 */
    float m_MasterVol;             /* 0x2C: follows m_MasterEnd */
    float m_MasterEnd;             /* 0x30 */
    float m_SrdRate;               /* 0x34: for surround output */
};

/* what plays an AIX file, with a value for each track */
struct AIX_WORK {
    enum {
        TRK_MAX = 2
    };

    int create(int rate, int time, int trk);
    void release();
    int standby(int afs, SDE_LONG_TBL *pTbl);
    int play(int afs, SDE_LONG_TBL *pTbl);
    void stop();
    void pause();
    void pauseOff();
    void setOutVol(float vol, int type, int trk);
    void setFade(float vol, float time, int trk);
    void setPan(int ch, int pan);
    int getStat();
    void *getAdxt(int trk);
    void setReloadTime(float time);

    void *m_Handle;                /* 0x00 */
    void *m_pWork;                 /* 0x04 */
    int m_WorkSize;                /* 0x08 */
    int m_TrkNum;                  /* 0x0C */
    int m_ChNum;                   /* 0x10 */
    float m_FadeVol[TRK_MAX];      /* 0x14: goes to m_FadeEnd in m_FadeTime frames */
    float m_FadeEnd[TRK_MAX];      /* 0x1C */
    float m_FadeTime[TRK_MAX];     /* 0x24 */
    float m_Vol[TRK_MAX];          /* 0x2C */
    float m_UpTime;                /* 0x34: for a fade without a time */
    float m_DownTime;              /* 0x38 */
    float m_MasterVol;             /* 0x3C: follows m_MasterEnd */
    float m_MasterEnd;             /* 0x40 */
    float m_SrdRate;               /* 0x44: for surround output */
};

class cAdx {
public:
    /* what getStat returns */
    enum {
        STAT_NONE = 0,
        STAT_ERROR = 6 /* GUESS */
    };
    enum {
        CH_ALL = -1,
        PAN_LEFT = -15,
        PAN_RIGHT = 15,
        POS_MAX = 127
    };
    /* m_Flag */
    enum {
        FLAG_FILE = 0x1,       /* setFile was called */
        FLAG_PAUSE = 0x2,
        FLAG_WAIT = 0x4,       /* GUESS: plays on while m_WaitCnt counts */
        FLAG_FADE_PAUSE = 0x8, /* waits while the volume of its fade is 0, does not stop */
        FLAG_SRD = 0x10
    };

    cAdx();
    virtual ~cAdx();

    void move();
    int setFile(int afs, SDE_LONG_HED *hed, int srd);
    int standby(int no); /* like play, but it waits for pauseOff */
    int play(int no);
    void release();
    void stop();
    void pause();
    void pauseOff();
    void setOutVol(float vol, int ch);
    void setFade(float vol, float time, int ch);
    void setPan(int pan, int ch);
    void setPos(int x, int y);
    int getStat();
    int checkFlag(unsigned int flag);
    void setFlag(unsigned int flag);
    void clearFlag(unsigned int flag);
    void setVol(float vol, int ch);
    float getVol(int ch);
    void setMasterVol(float vol, int now);
    void setWait(int frame);
    int isOpen();
    int isPause();
    int isSrd();
    int isFadeOut(); /* 1: the end of the fade is silence */
    int isAix(); /* more than one track */
    int getTrkNum();
    int getChNum();

protected:
    union {
        ADX_WORK m_Adx;
        AIX_WORK m_Aix;
    };                             /* 0x00 */
    int m_Open;                    /* 0x48 */
    unsigned int m_AdxFlag;        /* 0x4C */
    int m_WaitCnt;                 /* 0x50: frames until the pause ends */
    int m_OutType;                 /* 0x54 */
    int m_TrkNum;                  /* 0x58 */
    unsigned char m_User[0xF];     /* 0x5C: from the entry of the sound */
    unsigned char field_0x6b;      /* 0x6B */
    SDE_LONG_TBL *m_pTblTop;       /* 0x6C */
    SDE_LONG_TBL *m_pTbl;          /* 0x70 */
    int m_AfsNo;                   /* 0x74 */
    int m_No;                      /* 0x78 */
    void *m_pMem;                  /* 0x7C */
};                                 /* 0x80: virtual table */

extern cAdx Sde_player[];

#endif
