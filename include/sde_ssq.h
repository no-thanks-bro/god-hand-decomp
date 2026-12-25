/* The sequences of the sound driver: lists of commands that play the one shot sounds of their block. */
#ifndef SDE_SSQ_H
#define SDE_SSQ_H

#include "sde_iss.h"

/* GUESS: the names of the types and of their members */

/* one sequence of a block */
struct SDE_SSQ_TBL {
    enum {
        TYPE_BGM = 0x1 /* m_Type; without it: an effect */
    };
    enum {
        FLAG_EFX = 0x1 /* m_Flag */
    };
    enum {
        ATTR_PAN_SSQ = 0x2,    /* the pan comes from its commands */
        ATTR_PRIO_F = 0x10,
        ATTR_CHANGE = 0x20,    /* takes the place of a sequence with the same priority */
        ATTR_DUMMY = 0x8000    /* an entry without a sequence */
    };

    short m_BlkNo;                /* 0x00 */
    short m_ReqNo;                /* 0x02 */
    short m_SsqNo;                /* 0x04 */
    unsigned char m_Type;         /* 0x06 */
    signed char m_ChNo;           /* 0x07: the channel of its first track */
    signed char m_Prio;           /* 0x08 */
    signed char m_WorkNo;         /* 0x09 */
    unsigned short m_SetFlag;     /* 0x0A: what SdeSsqParamSet changes: 1 volume, 2 surround volume, 4 pan, 8 pitch */
    unsigned short m_Flag;        /* 0x0C */
    unsigned short m_Attr;        /* 0x0E */
    SDE_FADE m_Fade;              /* 0x10 */
    short m_SteVol;               /* 0x18 */
    short m_SrdVol;               /* 0x1A */
    short m_StePan;               /* 0x1C */
    short m_SrdDir;               /* 0x1E */
    int field_0x20;               /* 0x20 */
    short m_Pitch;                /* 0x24 */
    signed char m_Curve;          /* 0x26 */
    signed char field_0x27;       /* 0x27 */
    signed char m_Free[4];        /* 0x28 */
    int field_0x2c;               /* 0x2C */
};

struct SDE_SSQ_HED {
    int m_IssMax;                 /* 0x00 */
    SDE_ISS_TBL *m_pIss;          /* 0x04: the sounds that the sequences play */
    int field_0x08;               /* 0x08 */
    int field_0x0c;               /* 0x0C */
    SDE_CURVE_HED *m_pCurve;      /* 0x10 */
    int m_TblMax;                 /* 0x14 */
    SDE_SSQ_TBL *m_pTbl;          /* 0x18 */
    int *m_pSeq;                  /* 0x1C: where each sequence begins, counted from here */
};

struct SDE_SSQ_CMD {
    enum {
        CMD_NOP,
        CMD_NOTE_ON,
        CMD_NOTE_OFF,
        CMD_NOTE_PARAM,
        CMD_LOOP_TOP,
        CMD_LOOP_END,
        CMD_END,
        CMD_MAX = 8
    };

    int m_Wait;                   /* 0x0: frames before it */
    unsigned char m_Trk;          /* 0x4 */
    unsigned char m_Cmd;          /* 0x5 */
    unsigned short m_ReqNo;       /* 0x6 */
    unsigned short m_Vol;         /* 0x8 */
    unsigned short m_Pan;         /* 0xA */
    unsigned short m_Pitch;       /* 0xC */
    short m_DelayRnd;             /* 0xE: how far the sound may come later */
};

/* a request to the driver; it works on them once in a frame */
struct SDE_SSQ_REQ {
    enum {
        TYPE_CTRL = 0x10 /* m_Type: change a sequence that plays; else the type of a new one */
    };
    enum {
        CTRL_FADE,
        CTRL_PARAM
    };

    unsigned short m_BeFlag;      /* 0x00: in use */
    short m_No;                   /* 0x02 */
    int m_SndId;                  /* 0x04 */
    unsigned char m_Type;         /* 0x08 */
    unsigned char m_Kind;         /* 0x09 */
    short m_Ctrl;                 /* 0x0A */
    int field_0x0c;               /* 0x0C */
    SDE_SSQ_TBL m_Tbl;            /* 0x10 */
};

/* the sound of one track */
struct SDE_SSQ_NOTE {
    enum {
        BE_USE = 0x1,
        BE_PLAY = 0x2
    };

    unsigned short m_BeFlag;      /* 0x00 */
    short m_No;                   /* 0x02 */
    int m_SndId;                  /* 0x04 */
    short m_BlkNo;                /* 0x08 */
    short m_ReqNo;                /* 0x0A */
    unsigned short m_Vol;         /* 0x0C */
    unsigned short m_Pan;         /* 0x0E */
    unsigned short m_Pitch;       /* 0x10 */
    short m_Delay;                /* 0x12 */
};

/* a sequence that plays */
struct SDE_SSQ_WORK {
    /* bits of m_BeFlag */
    enum {
        BE_FADE = 0x100,
        BE_END = 0x1000 /* no more commands; waits for its last sounds */
    };
    /* bits of m_SetFlag: what the voices have to take over */
    enum {
        SET_VOL = 0x1,
        SET_PAN = 0x2,
        SET_PITCH = 0x4
    };
    enum {
        NOTE_MAX = 8
    };

    unsigned short m_BeFlag;      /* 0x00 */
    short m_No;                   /* 0x02 */
    int m_SndId;                  /* 0x04 */
    short m_BlkNo;                /* 0x08 */
    short m_ReqNo;                /* 0x0A */
    short m_SsqNo;                /* 0x0C */
    unsigned char m_Type;         /* 0x0E */
    unsigned char m_ChNo;         /* 0x0F */
    signed char m_Prio;           /* 0x10 */
    unsigned char field_0x11;     /* 0x11 */
    unsigned short m_SetFlag;     /* 0x12 */
    unsigned short m_Flag;        /* 0x14 */
    unsigned short m_Attr;        /* 0x16 */
    SDE_FADE m_Fade;              /* 0x18 */
    short m_SteVol;               /* 0x20 */
    short m_SrdVol;               /* 0x22 */
    short m_OutSteVol;            /* 0x24 */
    short m_OutSrdVol;            /* 0x26 */
    short m_StePan;               /* 0x28 */
    short m_Pitch;                /* 0x2A */
    SDE_SSQ_CMD *m_pTop;          /* 0x2C */
    SDE_SSQ_CMD *m_pCmd;          /* 0x30: the next one */
    SDE_SSQ_CMD *m_pLoop;         /* 0x34 */
    int m_Wait;                   /* 0x38 */
    signed char m_Trk;            /* 0x3C */
    signed char m_Cmd;            /* 0x3D */
    short field_0x3e;             /* 0x3E */
    SDE_SSQ_NOTE m_Note[NOTE_MAX]; /* 0x40 */
};

enum {
    SDE_SSQ_BLK_MAX = 48,
    SDE_SSQ_REQ_MAX = 96,
    SDE_SSQ_MAX = 48
};

/* what SdeSsqStatGet returns */
enum {
    SDE_SSQ_STAT_REQ = 0x1,
    SDE_SSQ_STAT_PLAY = 0x2,
    SDE_SSQ_STAT_FADE = 0x4
};

extern SDE_SSQ_HED Sde_ssq_hed[SDE_SSQ_BLK_MAX];
extern SDE_SSQ_REQ Sde_ssq_req[SDE_SSQ_REQ_MAX];
extern SDE_SSQ_WORK Sde_ssq_work[SDE_SSQ_MAX];

extern "C" {
void SdeSsqDataSet(short blk, SDE_ISS_FILE *file, int a, int b);
void SdeSsqDataClear(short blk);
int SdeSsqTblGet(short blk, short req, SDE_SSQ_TBL *tbl);
void SdeSsqTblClear(short blk, short req, SDE_SSQ_TBL *tbl);
int SdeSsqPlay(SDE_SSQ_TBL *tbl); /* returns the number of the sound, 0: none */
int SdeSsqParamSet(int id, SDE_SSQ_TBL *tbl);
int SdeSsqFadeSet(int id, short end, short time); /* id 0: all; time 0 or -1: stop */
int SdeSsqFadeSetAll(short end, short time);
int SdeSsqFadeSetId(int id, short end, short time);
int SdeSsqStatGet(int id); /* id 0: any */

void SdeSsqInit();
void SdeSsqMain();
void SdeSsqVolReset();
void SdeSsqReqMain();
int SdeSsqReqPlay(SDE_SSQ_REQ *req);
void SdeSsqNoteInit(SDE_SSQ_WORK *work);
int SdeSsqReqCtrl(SDE_SSQ_REQ *req);
void SdeSsqReqFade(SDE_SSQ_WORK *work, SDE_SSQ_REQ *req);
void SdeSsqReqParam(SDE_SSQ_WORK *work, SDE_SSQ_REQ *req);
void SdeSsqWorkMain();
void SdeSsqEndWait(SDE_SSQ_WORK *work);
void SdeSsqCmdMain(SDE_SSQ_WORK *work);
/* the commands; 1: m_pCmd stands on the next one already */
int SdeSsqCmdNop(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note);
int SdeSsqCmdNoteOn(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note);
int SdeSsqCmdNoteOff(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note);
int SdeSsqCmdNoteParam(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note);
int SdeSsqCmdLoopTop(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note);
int SdeSsqCmdLoopEnd(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note);
int SdeSsqCmdEnd(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note);
void SdeSsqNoteMain(SDE_SSQ_WORK *work);
void SdeSsqFadeMain(SDE_SSQ_WORK *work);
void SdeSsqOutMain(SDE_SSQ_WORK *work);
void SdeSsqNoteSet(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note);
SDE_SSQ_REQ *SdeSsqReqGet();
SDE_SSQ_REQ *SdeSsqReqSearchId(int id);
SDE_SSQ_WORK *SdeSsqWorkGet(SDE_SSQ_TBL *tbl);
SDE_SSQ_WORK *SdeSsqWorkSearchId(int id);
void SdeSsqWorkStop(SDE_SSQ_WORK *work, short time);
void SdeSsqNotePlay(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note);
void SdeSsqIssReqSet(SDE_SSQ_WORK *work, SDE_ISS_REQ *req);
void SdeSsqVoiceSet(SDE_SSQ_WORK *work, unsigned short type);
}

#endif
