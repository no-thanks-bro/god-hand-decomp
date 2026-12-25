/* The page of the test menu that plays ADX, AIX, AFS and ACX files from the disc or the host. */
#ifndef CADXTEST_H
#define CADXTEST_H

#include "adxt.h"
#include "sde_testmenu.h"

/* GUESS: the names of this class and of its members; the game has none for them */
class cAdxTest {
public:
    enum {
        ADXT_BUF_SIZE = 0x231E4
    };

    /* what the library tells of a sound */
    struct ADX_INFO {
        int m_NumSmpl;   /* 0x0 */
        int m_Sfreq;     /* 0x4 */
        int m_NumChan;   /* 0x8 */
        int m_FmtBps;    /* 0xC */
    };

    /* one player */
    struct ADXT_WRK {
        ADX_INFO m_Info;             /* 0x00 */
        int m_Time;                  /* 0x10: in samples */
        int m_DecNumSmpl;            /* 0x14 */
        float m_RemainTime;          /* 0x18 */
        int m_StatRead;              /* 0x1C */
        int m_Balance;               /* 0x20 */
        unsigned char field_0x24[0xC]; /* 0x24 */
        ADXT m_Adxt;                 /* 0x30 */
        void *m_pBuf;                /* 0x34 */
    };

    enum {
        ACX_CSR_ID,
        ACX_CSR_VOL,
        ACX_CSR_PAN_L,
        ACX_CSR_PAN_R,
        ACX_CSR_BALANCE,
        ACX_CSR_MAX
    };

    enum {
        VOL_MIN = -960,        /* in a tenth of a decibel */
        VOL_NO_MAX = 127,
        PAN_AUTO = -128,
        PAN_LEFT = -15,
        PAN_RIGHT = 15
    };

    struct ACX_WRK {
        unsigned char m_Pause;   /* 0x00 */
        unsigned char m_Error;   /* 0x01: number of the message, 0: none */
        unsigned char m_Id;      /* 0x02: the sound that plays */
        unsigned char field_0x03; /* 0x03 */
        short m_Vol;             /* 0x04 */
        short m_VolNo;           /* 0x06 */
        short m_Pan[2];          /* 0x08 */
        int m_Stat;              /* 0x0C */
        int m_IdMax;             /* 0x10 */
        ADXT_WRK m_Play;         /* 0x14 */
        ADXT_WRK m_Select;       /* 0x4C */
        void *m_pFile;           /* 0x84 */
    };

    void dispCursor(short x, short y, unsigned int color, unsigned int z);
    void smplToTime(int sfreq, int num, int *hour, int *min, int *sec, int *csec);
    short volToNo(short vol);
    int adxtCreate(ADXT_WRK *adxt, unsigned char *pause);
    void adxtCheckEnd(ADXT_WRK *adxt);
    void stopAll();
    void adxtRelease(ADXT_WRK *adxt, unsigned char *pause);
    void adxtDestroy(ADXT_WRK *adxt, unsigned char *pause);
    void adxtPause(ADXT_WRK *adxt, unsigned char *pause);
    int adxtCheckError(ADXT_WRK *adxt, unsigned char *pause);
    void moveCursor(sdeTestMenu *menu, unsigned char max);

    int acxMove(sdeTestMenu *menu);
    int acxPlay(ACX_WRK *acx);
    void acxEdit(sdeTestMenu *menu);
    void acxEditId(sdeTestMenu *menu);
    void acxChangeId(sdeTestMenu *menu);
    void acxGetInfo(sdeTestMenu *menu);
    void acxEditVol(sdeTestMenu *menu);
    void acxEditPan(sdeTestMenu *menu, unsigned char ch);
    void acxEditBalance(sdeTestMenu *menu);
    void acxDisp();
    void acxRelease();

    unsigned char m_Mode;            /* 0x000 */
    unsigned char field_0x01;        /* 0x001 */
    unsigned char m_Step;            /* 0x002 */
    unsigned char field_0x03;        /* 0x003 */
    unsigned char m_Csr;             /* 0x004 */
    unsigned char field_0x05[2];     /* 0x005 */
    unsigned char m_AcxId;           /* 0x007 */
    unsigned char field_0x08[0x468]; /* 0x008 */
    ACX_WRK m_Acx;                   /* 0x470 */
};

extern unsigned short deciBelTbl[];

extern "C" {
void func_002E0DE8(int x, int y, int color, const char *fmt, ...);
void func_0031C900(void *p);
}

#endif
