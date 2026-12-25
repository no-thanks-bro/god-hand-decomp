/* A player for a long sound of the sound driver: an ADX or AIX file inside of an AFS file. */
#ifndef CADX_H
#define CADX_H

/* GUESS: the names of the types, of their members and of the methods */

/* one long sound of a block */
struct SDE_LONG_TBL {
    enum {
        SRD_MAX = 2 /* m_SrdType: from here on never in surround */
    };

    unsigned char field_0x00[0xA]; /* 0x00 */
    unsigned char m_TrkMax;        /* 0x0A */
    unsigned char m_OutType : 2;   /* 0x0B */
    unsigned char m_SrdType : 2;
    unsigned char field_0x0b_4 : 4;
    unsigned char m_Vol;           /* 0x0C: 0 to 127 */
    unsigned char field_0x0d[0x4]; /* 0x0D */
    unsigned char m_User[0xF];     /* 0x11 */
};

struct SDE_LONG_HED {
    int field_0x00;                /* 0x0 */
    SDE_LONG_TBL *m_pTbl;          /* 0x4 */
    int field_0x08;                /* 0x8 */
};

enum {
    SDE_LONG_AFS = 0x82 /* number of the AFS file with the long sounds of block 0 */
};

/* what plays an ADX file */
struct ADX_WORK {
    void *m_Handle;                /* 0x00 */
    unsigned char field_0x04[0x10]; /* 0x04 */
    float m_FadeVol;               /* 0x14: goes to m_FadeEnd in m_FadeTime frames */
    float m_FadeEnd;               /* 0x18 */
    float m_FadeTime;              /* 0x1C */
    float m_Vol;                   /* 0x20 */
    float m_UpTime;                /* 0x24: for a fade without a time */
    float m_DownTime;              /* 0x28 */
    float m_MasterVol;             /* 0x2C: follows m_MasterEnd */
    float m_MasterEnd;             /* 0x30 */
};

/* what plays an AIX file, with a value for each track */
struct AIX_WORK {
    enum {
        TRK_MAX = 2
    };

    void *m_Handle;                /* 0x00 */
    unsigned char field_0x04[0x8]; /* 0x04 */
    int m_TrkNum;                  /* 0x0C */
    unsigned char field_0x10[0x4]; /* 0x10 */
    float m_FadeVol[TRK_MAX];      /* 0x14: goes to m_FadeEnd in m_FadeTime frames */
    float m_FadeEnd[TRK_MAX];      /* 0x1C */
    float m_FadeTime[TRK_MAX];     /* 0x24 */
    float m_Vol[TRK_MAX];          /* 0x2C */
    float m_UpTime;                /* 0x34: for a fade without a time */
    float m_DownTime;              /* 0x38 */
    float m_MasterVol;             /* 0x3C: follows m_MasterEnd */
    float m_MasterEnd;             /* 0x40 */
    float field_0x44;              /* 0x44 */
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
    int isOpen();
    int isPause();
    int isSrd();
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
    int field_0x50;                /* 0x50 */
    int m_OutType;                 /* 0x54 */
    int m_TrkNum;                  /* 0x58 */
    unsigned char m_User[0xF];     /* 0x5C: from the entry of the sound */
    unsigned char field_0x6b;      /* 0x6B */
    SDE_LONG_TBL *m_pTblTop;       /* 0x6C */
    SDE_LONG_TBL *m_pTbl;          /* 0x70 */
    int m_AfsNo;                   /* 0x74 */
    int m_No;                      /* 0x78 */
    int field_0x7c;                /* 0x7C */
};                                 /* 0x80: virtual table */

extern cAdx Sde_player[];
extern SDE_LONG_HED *Sde_long_hed[]; /* one for each block */

#endif
