/* The page of the test menu that plays ADX, AIX, AFS and ACX files from the disc or the host. */
#ifndef CADXTEST_H
#define CADXTEST_H

#include "adxf.h"
#include "adxt.h"
#include "aixp.h"
#include "sde_dir.h"
#include "sde_testmenu.h"

/* GUESS: the names of this class and of its members; the game has none for them */
class cAdxTest {
public:
    /* the pages, m_Mode */
    enum {
        MODE_SELECT,
        MODE_FILE,
        MODE_ADX,
        MODE_AIX,
        MODE_AFS,
        MODE_ACX,
        MODE_MAX
    };

    /* the steps of the page that opens the files */
    enum {
        FILE_STEP_DIR,
        FILE_STEP_SELECT,
        FILE_STEP_ADX_INFO,
        FILE_STEP_AIX_INFO,
        FILE_STEP_AFS_OPEN,
        FILE_STEP_AFS_READ,
        FILE_STEP_AFS_INFO,
        FILE_STEP_ACX_INFO,
        FILE_STEP_ADX_ERROR,
        FILE_STEP_AIX_ERROR,
        FILE_STEP_AFS_ERROR,
        FILE_STEP_ACX_ERROR,
        FILE_STEP_DIR_ERROR
    };

    enum {
        FILE_LINE_MAX = 10 /* files on the screen */
    };

    /* the numbers in m_Error */
    enum {
        ERROR_MEMORY = 1,
        ERROR_HANDLE = 2
    };

    enum {
        ADXT_BUF_SIZE = 0x231E4,
        AIXP_BUF_SIZE = 0x8C6D0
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
        int m_NumIbuf;               /* 0x24: sectors that wait in the buffer */
        int m_NumEe;                 /* 0x28: samples that wait in the memory of the EE */
        int m_NumIop;                /* 0x2C: and in that of the IOP */
        ADXT m_Adxt;                 /* 0x30 */
        void *m_pBuf;                /* 0x34 */
    };

    enum {
        ADX_MAX = 10
    };

    enum {
        ADX_CSR_BLOCK,
        ADX_CSR_VOL,
        ADX_CSR_PAN_L,
        ADX_CSR_PAN_R,
        ADX_CSR_BALANCE,
        ADX_CSR_MAX
    };

    /* one of the blocks that play an ADX file each */
    struct ADX_WRK {
        unsigned char m_Pause;         /* 0x00 */
        unsigned char m_Error;         /* 0x01: number of the message, 0: none */
        unsigned char field_0x02[2];   /* 0x02 */
        short m_Vol;                   /* 0x04 */
        short m_VolNo;                 /* 0x06 */
        short m_Pan[2];                /* 0x08 */
        int m_Stat;                    /* 0x0C */
        ADXT_WRK m_Play;               /* 0x10 */
    };

    /* what the library tells of a sound of several tracks */
    struct AIX_INFO {
        int m_NumSmpl;   /* 0x00 */
        int m_Sfreq;     /* 0x04 */
        int m_NumTrack;  /* 0x08 */
        int m_NumPhrase; /* 0x0C */
        int m_NumSong;   /* 0x10 */
    };

    enum {
        TRACK_MAX = 4
    };

    /* one player of several tracks; in the lists of the tracks 0 stands for all of them */
    struct AIXP_WRK {
        AIX_INFO m_Info;                     /* 0x00 */
        int m_Time;                          /* 0x14: in samples */
        unsigned char m_Mute[TRACK_MAX + 1]; /* 0x18 */
        AIXP m_Aixp;                         /* 0x20 */
        void *m_pBuf;                        /* 0x24 */
    };

    enum {
        AIX_CSR_VOL,
        AIX_CSR_PAN_L,
        AIX_CSR_PAN_R,
        AIX_CSR_MUTE,
        AIX_CSR_MAX
    };

    struct AIX_WRK {
        unsigned char m_Pause;         /* 0x00 */
        unsigned char m_Error;         /* 0x01: number of the message, 0: none */
        unsigned char m_Track;         /* 0x02: the track that is changed, 0: all */
        unsigned char field_0x03;      /* 0x03 */
        short m_Vol[TRACK_MAX + 1];    /* 0x04 */
        short m_VolNo[TRACK_MAX + 1];  /* 0x0E */
        short m_PanL[TRACK_MAX + 1];   /* 0x18 */
        short m_PanR[TRACK_MAX + 1];   /* 0x22 */
        int m_Stat;                    /* 0x2C */
        AIXP_WRK m_Play;               /* 0x30 */
    };

    enum {
        AFS_CSR_ID,
        AFS_CSR_VOL,
        AFS_CSR_PAN_L,
        AFS_CSR_PAN_R,
        AFS_CSR_BALANCE, /* of an ADX file; the mute switch of an AIX file */
        AFS_CSR_MAX
    };

    /* the steps of a change of the file */
    enum {
        AFS_STEP_SELECT,
        AFS_STEP_READ,
        AFS_STEP_INFO
    };

    /* the head of an AFS file */
    struct AFS_FILE {
        unsigned char field_0x00[8]; /* 0x0 */
        int m_FileNum;               /* 0x8 */
    };

    struct AFS_WRK {
        /* bits of m_Type: the file is an AIX file */
        enum {
            PLAY_AIX = 1,
            SELECT_AIX = 2
        };

        unsigned char m_Pause;         /* 0x00 */
        unsigned char m_Error;         /* 0x01: number of the message, 0: none */
        unsigned char m_Id;            /* 0x02: the file that plays */
        unsigned char m_Type;          /* 0x03 */
        unsigned char m_Track;         /* 0x04: the track that is changed, 0: all */
        unsigned char field_0x05[3];   /* 0x05 */
        short m_Vol[TRACK_MAX + 1];    /* 0x08 */
        short m_VolNo[TRACK_MAX + 1];  /* 0x12 */
        short m_PanL[TRACK_MAX + 1];   /* 0x1C */
        short m_PanR[TRACK_MAX + 1];   /* 0x26 */
        int m_Stat;                    /* 0x30 */
        ADXT_WRK m_Play;               /* 0x34 */
        ADXT_WRK m_Select;             /* 0x6C */
        AIXP_WRK m_AixPlay;            /* 0xA4 */
        AIXP_WRK m_AixSelect;          /* 0xCC */
        ADXF m_Adxf;                   /* 0xF4 */
        int *m_AdxfPtr;                /* 0xF8: the first sector of the file */
        AFS_FILE *m_pFile;             /* 0xFC */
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

    /* the head of an ACX file */
    struct ACX_FILE {
        unsigned char field_0x00[4]; /* 0x0 */
        unsigned int m_FileNum;      /* 0x4: the high byte first */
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
        ACX_FILE *m_pFile;       /* 0x84 */
    };

    cAdxTest();
    ~cAdxTest();
    void move(sdeTestMenu *menu);
    int selectMode(sdeTestMenu *menu);
    int fileMove(sdeTestMenu *menu);
    void fileReadDir();
    void fileSelect(sdeTestMenu *menu);
    void fileOpen();
    int readDir();
    void fileOpenAdx();
    void fileOpenAix();
    void fileOpenAfs();
    void fileOpenAcx();
    void fileGetAdxInfo();
    void fileGetAixInfo();
    void fileReadAfs();
    void fileCheckAfsRead();
    void fileGetAfsInfo();
    void fileGetAcxInfo();
    void fileDispError(sdeTestMenu *menu, unsigned char step);
    void fileDispDirError(sdeTestMenu *menu);
    void fileDisp();
    void fileDispCursor();
    void releaseAll();
    void dispCursor(short x, short y, unsigned int color, unsigned int z);
    void smplToTime(int sfreq, int num, int *hour, int *min, int *sec, int *csec);
    short volToNo(short vol);
    int adxMove(sdeTestMenu *menu);
    int adxtCreate(ADXT_WRK *adxt, unsigned char *pause);
    int adxPlay(ADX_WRK *adx);
    void adxtCheckEnd(ADXT_WRK *adxt);
    void stopAll();
    void adxStopAll();
    void adxtRelease(ADXT_WRK *adxt, unsigned char *pause);
    void adxtDestroy(ADXT_WRK *adxt, unsigned char *pause);
    void adxtPause(ADXT_WRK *adxt, unsigned char *pause);
    int adxtCheckError(ADXT_WRK *adxt, unsigned char *pause);
    void moveCursor(sdeTestMenu *menu, unsigned char max);
    void adxEdit(sdeTestMenu *menu);
    void adxEditBlock(sdeTestMenu *menu);
    void adxEditVol(sdeTestMenu *menu);
    void adxEditPan(sdeTestMenu *menu, unsigned char ch);
    void adxEditBalance(sdeTestMenu *menu);
    void adxDisp();

    int afsReadEnd(AFS_WRK *afs);
    int afsGetInfo(AFS_WRK *afs);

    int aixMove(sdeTestMenu *menu);
    int aixpCreate(AIXP_WRK *aixp, unsigned char *pause);
    int aixPlay(AIX_WRK *aix);
    void aixpCheckEnd(AIXP_WRK *aixp);
    void aixpRelease(AIXP_WRK *aixp, unsigned char *pause);
    void aixpDestroy(AIXP_WRK *aixp, unsigned char *pause);
    void aixpPause(AIXP_WRK *aixp, unsigned char *pause);
    void aixMoveTrack(sdeTestMenu *menu);
    void aixEdit(sdeTestMenu *menu);
    void aixEditVol(sdeTestMenu *menu);
    void aixChangeVol(AIX_WRK *aix);
    void aixSetVol(AIX_WRK *aix);
    void aixEditPan(sdeTestMenu *menu, unsigned char ch);
    void aixChangePan(AIX_WRK *aix, unsigned char ch);
    int aixIsSamePan(AIX_WRK *aix, unsigned char ch);
    void aixSetPan(AIX_WRK *aix);
    void aixEditMute(sdeTestMenu *menu);
    int aixIsSameMute(AIX_WRK *aix);
    int aixpIsMute(AIXP_WRK *aixp);
    void aixDisp();

    int afsMove(sdeTestMenu *menu);
    void afsCheckEnd(AFS_WRK *afs);
    int afsPlay(AFS_WRK *afs);
    void afsSetVol(AFS_WRK *afs, unsigned char aix);
    int afsIsMute(AIXP_WRK *aixp);
    void afsSetPan(AFS_WRK *afs, unsigned char aix);
    void afsCheckError(AFS_WRK *afs);
    void afsPause(AFS_WRK *afs);
    void afsStop(AFS_WRK *afs);
    int afsGetNumTrack(AFS_WRK *afs) {
        if (afs->m_Type & AFS_WRK::PLAY_AIX) {
            AIXP_WRK *aix = &afs->m_AixPlay;

            if (aix->m_Aixp) {
                return aix->m_Info.m_NumTrack;
            }
        } else {
            if (afs->m_Play.m_Adxt) {
                return 0;
            }
        }
        if (afs->m_Type & AFS_WRK::SELECT_AIX) {
            return afs->m_AixSelect.m_Info.m_NumTrack;
        }
        return 0;
    }
    void afsMoveTrack(sdeTestMenu *menu);
    void afsEdit(sdeTestMenu *menu);
    void afsGetStat(AFS_WRK *afs);
    void afsEditId(sdeTestMenu *menu);
    void afsChangeId(sdeTestMenu *menu);
    void afsCheckRead(sdeTestMenu *menu);
    void afsCheckInfo(sdeTestMenu *menu);
    void afsEditVol(sdeTestMenu *menu);
    void afsChangeVol(AFS_WRK *afs);
    void afsEditPan(sdeTestMenu *menu, unsigned char ch);
    void afsChangePan(AFS_WRK *afs, unsigned char ch);
    int afsIsSamePan(AFS_WRK *afs, unsigned char ch);
    void afsEditBalanceMute(sdeTestMenu *menu);
    void afsEditBalance(sdeTestMenu *menu);
    void afsEditMute(sdeTestMenu *menu);
    int afsIsSameMute(AFS_WRK *afs);
    void afsDisp();
    void afsDispStat(AFS_WRK *afs);
    void afsDispPlay(AFS_WRK *afs);
    void afsDispSelect(AFS_WRK *afs);
    void afsDispParam(AFS_WRK *afs);
    void afsDispVolPan(AFS_WRK *afs, unsigned char track);
    void afsDispBalanceMute(AFS_WRK *afs);
    void afsDispBalance(int balance);
    void afsDispMute(AFS_WRK *afs, AIXP_WRK *aixp);
    void afsRelease();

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
    unsigned char m_ModeCsr;         /* 0x001 */
    unsigned char m_Step;            /* 0x002 */
    unsigned char m_DispBuf;         /* 0x003: the page of an ADX file shows how full the buffers are */
    unsigned char m_Csr;             /* 0x004 */
    unsigned char m_Block;           /* 0x005: the ADX block that is changed */
    unsigned char m_AfsId;           /* 0x006 */
    unsigned char m_AcxId;           /* 0x007 */
    unsigned int m_FileTop;          /* 0x008: the first file on the screen */
    unsigned int m_FileCsr;          /* 0x00C */
    sdeDir *m_pDir;                  /* 0x010 */
    char *m_AdxName[ADX_MAX];        /* 0x014: these four are std::string */
    char *m_AixName;                 /* 0x03C */
    char *m_AfsName;                 /* 0x040 */
    char *m_AcxName;                 /* 0x044 */
    ADX_WRK m_Adx[ADX_MAX];          /* 0x048 */
    AIX_WRK m_Aix;                   /* 0x318 */
    AFS_WRK m_Afs;                   /* 0x370 */
    ACX_WRK m_Acx;                   /* 0x470 */
};

extern cAdxTest *Sde_adx_test;
extern short deciBelTbl[];
extern const char *adxtStatName[];
extern const char *pauseName[];
extern const char *adxtErrorName[];
extern const char *aixpStatName[];
extern const char *muteName[];
extern const char *modeName[];
extern const char *fileErrorName[];
extern const char *handleErrorName[];

void DebugPrintf(short x, short y, int color, const char *fmt, ...);

unsigned int SwapEndian(unsigned int n);
void DrawRect(short (*pos)[2], unsigned int color, unsigned int z);
void DrawLine(short x0, short y0, short x1, short y1, unsigned int color, unsigned int z);
void DrawLines(short (*pos)[2], short num, unsigned int color, unsigned int z);

extern "C" {
void *func_0031C890(unsigned int size);
void *func_0031C8B8(unsigned int size, unsigned int align);
void func_0031C900(void *p);
}

#endif
